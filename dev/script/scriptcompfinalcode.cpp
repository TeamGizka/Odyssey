///////////////////////////////////////////////////////////////////////////////
//  scriptcompfinalcode.cpp
//
//  The script compiler: the parse tree to the code of the virtual machine.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include "script.h"
#include "scriptinternal.h"
#include "exotlktable.h"

// PC 0x00478EB0
template void CExoArrayList<CExoString>::SetSize(int nSize);

int CScriptCompiler::GenerateFinalCodeFromParseTree(const CExoString& sFileName)
{
    int nState;
    int nRule;
    int nTerm;
    CScriptParseTreeNode* pCurrentTree;
    CScriptParseTreeNode* pReturnTree;

    if (PopSRStack(&nState, &nRule, &nTerm, &pCurrentTree, &pReturnTree) != TRUE)
    {
        OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_FATAL_COMPILER_ERROR, NULL);
        return CleanUpAfterCompile(STRREF_CSCRIPTCOMPILER_ERROR_FATAL_COMPILER_ERROR, NULL);
    }

    m_nTotalCompileNodes = 1;

    int nReturnValue = InstallLoader();
    CScriptParseTreeNode* pNewReturnTree = InsertGlobalVariablesInParseTree(pReturnTree);

    if (nReturnValue >= 0)
    {
        nReturnValue = WalkParseTree(pNewReturnTree);
    }
    else
    {
        OutputWalkTreeError(nReturnValue, NULL);
    }

    if (m_nCompileSymbolicOutput != 0)
    {
        BOOL bOptimizeBinaryCodeLength = m_bOptimizeBinaryCodeLength;
        m_bOptimizeBinaryCodeLength = FALSE;
        nReturnValue = DetermineLocationOfCode();
        m_bOptimizeBinaryCodeLength = bOptimizeBinaryCodeLength;
        if (nReturnValue < 0)
        {
            return CleanUpAfterCompile(nReturnValue, pNewReturnTree);
        }

        nReturnValue = ResolveLabels();
        if (nReturnValue < 0)
        {
            return CleanUpAfterCompile(nReturnValue, pNewReturnTree);
        }

        ResolveDebuggingInformation();
    }
    else
    {
        nReturnValue = DetermineLocationOfCode();
        if (nReturnValue < 0)
        {
            return CleanUpAfterCompile(nReturnValue, pNewReturnTree);
        }

        nReturnValue = ResolveLabels();
        if (nReturnValue < 0)
        {
            return CleanUpAfterCompile(nReturnValue, pNewReturnTree);
        }

        ResolveDebuggingInformation();
        WriteResolvedOutput();
    }

    nReturnValue = WriteDebuggerOutputToFile(sFileName);
    if (nReturnValue < 0)
    {
        return CleanUpAfterCompile(nReturnValue, pNewReturnTree);
    }
    return CleanUpAfterCompile(0, pNewReturnTree);
}

int CScriptCompiler::InstallLoader()
{
    if (m_bCompileConditionalOrMain == TRUE)
    {
        m_bSavedCompileConditionalFile = m_bCompileConditionalFile;
        if (GetIdentifierByName("main") >= 0)
        {
            m_bCompileConditionalFile = FALSE;
        }
        else if (GetIdentifierByName("StartingConditional") >= 0)
        {
            m_bCompileConditionalFile = TRUE;
        }
        else
        {
            m_bCompileConditionalFile = FALSE;
        }
    }

    int nMainIdentifier;
    if (m_bCompileConditionalFile == FALSE)
    {
        nMainIdentifier = GetIdentifierByName("main");
        if (nMainIdentifier < 0)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_NO_FUNCTION_MAIN_IN_SCRIPT;
        }
        if (m_pcIdentifierList[nMainIdentifier].m_nReturnType != CSCRIPTCOMPILER_TOKEN_VOID_IDENTIFIER)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_FUNCTION_MAIN_MUST_HAVE_VOID_RETURN_VALUE;
        }
        if (m_pcIdentifierList[nMainIdentifier].m_nParameters != 0)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_FUNCTION_MAIN_MUST_HAVE_NO_PARAMETERS;
        }
    }
    else
    {
        nMainIdentifier = GetIdentifierByName("StartingConditional");
        if (nMainIdentifier < 0)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_NO_FUNCTION_INTSC_IN_SCRIPT;
        }
        if (m_pcIdentifierList[nMainIdentifier].m_nReturnType != CSCRIPTCOMPILER_TOKEN_INTEGER_IDENTIFIER)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_FUNCTION_INTSC_MUST_HAVE_VOID_RETURN_VALUE;
        }
        if (m_pcIdentifierList[nMainIdentifier].m_nParameters != 0)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_FUNCTION_INTSC_MUST_HAVE_NO_PARAMETERS;
        }
    }

    BOOL bGlobalVariablesPresent = FALSE;
    if (m_pGlobalVariableParseTree != NULL)
    {
        bGlobalVariablesPresent = TRUE;
    }

    m_pcIdentifierList[m_nOccupiedIdentifiers].m_psIdentifier = "#loader";
    m_pcIdentifierList[m_nOccupiedIdentifiers].m_nNameHash = HashString("#loader");
    m_pcIdentifierList[m_nOccupiedIdentifiers].m_nIdentifierLength = 7;
    m_pcIdentifierList[m_nOccupiedIdentifiers].m_nBinarySourceStart = m_nBinaryCodeLength;
    m_pcIdentifierList[m_nOccupiedIdentifiers].m_nBinaryDestinationStart = -1;
    m_pcIdentifierList[m_nOccupiedIdentifiers].m_nBinaryDestinationFinish = -1;
    m_pcIdentifierList[m_nOccupiedIdentifiers].m_nParameters = 0;
    m_pcIdentifierList[m_nOccupiedIdentifiers].m_nReturnType = CSCRIPTCOMPILER_TOKEN_VOID_IDENTIFIER;
    HashManagerAdd(1, m_nOccupiedIdentifiers);

    if (m_pcIdentifierList[nMainIdentifier].m_nReturnType == CSCRIPTCOMPILER_TOKEN_INTEGER_IDENTIFIER)
    {
        m_pcIdentifierList[m_nOccupiedIdentifiers].m_nReturnType = CSCRIPTCOMPILER_TOKEN_INTEGER_IDENTIFIER;

        ++m_nOccupiedVariables;
        ++m_nVarStackRecursionLevel;
        ++m_nGlobalVariables;

        m_pcVarStackList[m_nOccupiedVariables].m_psVarName = "#retval";
        m_pcVarStackList[m_nOccupiedVariables].m_nVarType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
        m_pcVarStackList[m_nOccupiedVariables].m_nVarLevel = m_nVarStackRecursionLevel;
        m_pcVarStackList[m_nOccupiedVariables].m_nVarRunTimeLocation = m_nStackCurrentDepth * 4;

        int nOccupiedVariables = m_nOccupiedVariables;
        int nStackCurrentDepth = m_nStackCurrentDepth;
        int nGlobalVariableSize = m_nGlobalVariableSize;
        AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, TRUE);
        AddToSymbolTableVarStack(nOccupiedVariables, nStackCurrentDepth, nGlobalVariableSize);
        --m_nStackCurrentDepth;
    }

    if (m_nCompileSymbolicOutput == 0)
    {
        m_pchOutputCode[m_nOutputCodeLength] = VM_JSR;
        m_pchOutputCode[m_nOutputCodeLength + 1] = 0;

        AddSymbolToQueryList(m_nOutputCodeLength + 2, CSCRIPTCOMPILER_SYMBOL_FUNCTION_ENTRY, 0, bGlobalVariablesPresent ? 1 : 2);
        m_nOutputCodeLength += 6;
    }
    else
    {
        PrintBinaryAddress();
        if (bGlobalVariablesPresent)
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "JSR FE_#globals\n");
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 16;
        }
        else if (m_bCompileConditionalFile)
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "JSR FE_StartingConditional\n");
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 27;
        }
        else
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "JSR FE_main\n");
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 12;
        }
    }
    m_nBinaryCodeLength += 6;

    if (m_nCompileSymbolicOutput == 0)
    {
        m_pchOutputCode[m_nOutputCodeLength] = VM_RETN;
        m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
        m_nOutputCodeLength += 2;
    }
    else
    {
        PrintBinaryAddress();
        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RETN\n");
        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 5;
    }
    m_nBinaryCodeLength += 2;

    m_pcIdentifierList[m_nOccupiedIdentifiers].m_nBinarySourceFinish = m_nBinaryCodeLength;

    ++m_nOccupiedIdentifiers;
    if (m_nOccupiedIdentifiers >= CSCRIPTCOMPILER_MAX_IDENTIFIERS)
    {
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_IDENTIFIER_LIST_FULL, NULL);
    }

    return 0;
}

CScriptParseTreeNode* CScriptCompiler::InsertGlobalVariablesInParseTree(CScriptParseTreeNode* pOldTree)
{
    if (m_pGlobalVariableParseTree == NULL)
    {
        return pOldTree;
    }

    CScriptParseTreeNode* pNewNode = CreateScriptParseTreeNode(CSCRIPTCOMPILER_OPERATION_FUNCTIONAL_UNIT, m_pGlobalVariableParseTree, pOldTree);
    m_pGlobalVariableParseTree = NULL;

    return pNewNode;
}

int CScriptCompiler::WalkParseTree(CScriptParseTreeNode* pNode)
{
    if (pNode != NULL)
    {
        int nReturnCode = PreVisitGenerateCode(pNode);
        if (nReturnCode == 0)
        {
            nReturnCode = WalkParseTree(pNode->pLeft);
            if (nReturnCode == 0)
            {
                nReturnCode = InVisitGenerateCode(pNode);
                if (nReturnCode == 0)
                {
                    nReturnCode = WalkParseTree(pNode->pRight);
                    if (nReturnCode == 0)
                    {
                        nReturnCode = PostVisitGenerateCode(pNode);
                    }
                }
            }
        }

        if (nReturnCode > 0)
        {
            nReturnCode = 0;
        }

        if (nReturnCode != 0)
        {
            return nReturnCode;
        }

        if (m_nOutputCodeLength >= m_nOutputCodeSize - CSCRIPTCOMPILER_OUTPUT_CODE_SLACK)
        {
            m_nOutputCodeSize += CSCRIPTCOMPILER_OUTPUT_CODE_BLOCK_SIZE;
            char* pNewArray = new char[m_nOutputCodeSize];
            memcpy(pNewArray, m_pchOutputCode, m_nOutputCodeLength);
            delete[] m_pchOutputCode;
            m_pchOutputCode = pNewArray;
        }

        return nReturnCode;
    }

    return 0;
}

int CScriptCompiler::OutputWalkTreeError(int nError, CScriptParseTreeNode* pNode)
{
    STR_RES strRes;
    g_pExoBase->GetTlkTable()->Fetch(-nError, strRes, 0, FALSE, TRUE);

    CExoString* psFileName;
    if (pNode != NULL && pNode->m_nFile != -1)
    {
        psFileName = m_ppsNodeFileNames[pNode->m_nFile];
    }
    else
    {
        psFileName = &m_pcIncludeFileStack[m_nCompileFileLevel].m_sFileName;
    }

    int nLine = 0;
    if (pNode != NULL)
    {
        nLine = pNode->nLine;
    }

    OutputError(nError, psFileName, nLine, strRes.m_sString);
    return STRREF_CSCRIPTCOMPILER_ERROR_REPORTED;
}

int CScriptCompiler::CleanUpAfterCompile(int nReturnValue, CScriptParseTreeNode* pReturnTree)
{
    DeleteParseTree(FALSE, pReturnTree);

    if (nReturnValue < 0)
    {
        if (m_bAutomaticCleanUpAfterCompiles == TRUE)
        {
            ClearCompiledScriptCode();
        }
        else
        {
            m_nOutputCodeLength = 0;
        }
    }

    DeleteParseTree(FALSE, m_pGlobalVariableParseTree);
    m_pGlobalVariableParseTree = NULL;

    ClearUserDefinedIdentifiers();
    ClearAllSymbolLists();

    if (m_bCompileConditionalOrMain == TRUE)
    {
        m_bCompileConditionalFile = m_bSavedCompileConditionalFile;
    }

    return nReturnValue;
}

int CScriptCompiler::DetermineLocationOfCode()
{
    if (m_bOptimizeBinaryCodeLength == TRUE)
    {
        m_nFinalBinarySize = CSCRIPTCOMPILER_BINARY_SCRIPT_HEADER;
        return ValidateLocationOfIdentifier("#loader");
    }

    m_nFinalBinarySize = m_nOutputCodeLength;

    for (int nCount = m_nMaxPredefinedIdentifierId; nCount <= m_nOccupiedIdentifiers; nCount++)
    {
        if (m_pcIdentifierList[nCount].m_nBinarySourceStart != -1)
        {
            m_pcIdentifierList[nCount].m_nBinaryDestinationStart = m_pcIdentifierList[nCount].m_nBinarySourceStart;
            m_pcIdentifierList[nCount].m_nBinaryDestinationFinish = m_pcIdentifierList[nCount].m_nBinarySourceFinish;
        }
    }

    return 0;
}

int CScriptCompiler::ResolveLabels()
{
    CExoString sFunctionName;

    for (int nCount = 0; nCount < m_nSymbolQueryList; ++nCount)
    {
        int nResolvedLocationOfAddress = m_pSymbolQueryList[nCount].m_nLocationPointer;

        int nQueryIdentifier = 0;
        BOOL bFoundIdentifier = FALSE;
        for (int nCount2 = m_nMaxPredefinedIdentifierId; nCount2 < m_nOccupiedIdentifiers; ++nCount2)
        {
            if (nResolvedLocationOfAddress >= m_pcIdentifierList[nCount2].m_nBinarySourceStart &&
                nResolvedLocationOfAddress < m_pcIdentifierList[nCount2].m_nBinarySourceFinish)
            {
                bFoundIdentifier = TRUE;
                nQueryIdentifier = nCount2;
            }
        }

        if (bFoundIdentifier == FALSE)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, NULL);
        }

        if (m_pcIdentifierList[nQueryIdentifier].m_nBinaryDestinationStart != -1)
        {
            nResolvedLocationOfAddress += m_pcIdentifierList[nQueryIdentifier].m_nBinaryDestinationStart - m_pcIdentifierList[nQueryIdentifier].m_nBinarySourceStart;

            BOOL bMatch = FALSE;
            int nLabel = m_pnSymbolLabelChain[m_pSymbolQueryList[nCount].m_nSubType1 & (CSCRIPTCOMPILER_SYMBOL_LABEL_CHAINS - 1)];
            while (nLabel != -1 && bMatch == FALSE)
            {
                if (m_pSymbolQueryList[nCount].m_nSubType1 == m_pSymbolLabelList[nLabel].m_nSubType1 &&
                    m_pSymbolQueryList[nCount].m_nSubType2 == m_pSymbolLabelList[nLabel].m_nSubType2 &&
                    m_pSymbolQueryList[nCount].m_nType == m_pSymbolLabelList[nLabel].m_nType)
                {
                    int nIdentifier;
                    if (m_pSymbolQueryList[nCount].m_nType == CSCRIPTCOMPILER_SYMBOL_FUNCTION_ENTRY ||
                        m_pSymbolQueryList[nCount].m_nType == CSCRIPTCOMPILER_SYMBOL_FUNCTION_EXIT)
                    {
                        if (m_pSymbolQueryList[nCount].m_nSubType2 == 0 && m_pSymbolQueryList[nCount].m_nSubType1 != 0)
                        {
                            nIdentifier = m_pSymbolQueryList[nCount].m_nSubType1;
                        }
                        else
                        {
                            CExoString sSymbolName = GetFunctionNameFromSymbolSubTypes(m_pSymbolQueryList[nCount].m_nSubType1, m_pSymbolQueryList[nCount].m_nSubType2);
                            nIdentifier = GetIdentifierByName(sSymbolName);
                            if (nIdentifier < 0)
                            {
                                if (sSymbolName == "")
                                {
                                    return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, NULL);
                                }
                                return OutputIdentifierError(sSymbolName, nIdentifier);
                            }
                        }
                    }
                    else
                    {
                        nIdentifier = nQueryIdentifier;
                    }

                    int nLabelLocation = m_pSymbolLabelList[nLabel].m_nLocationPointer + (m_pcIdentifierList[nIdentifier].m_nBinaryDestinationStart - m_pcIdentifierList[nIdentifier].m_nBinarySourceStart);
                    int nJmpLength = nLabelLocation - (nResolvedLocationOfAddress - 2);

                    m_pchOutputCode[m_pSymbolQueryList[nCount].m_nLocationPointer] = (char)((nJmpLength >> 24) & 0xff);
                    m_pchOutputCode[m_pSymbolQueryList[nCount].m_nLocationPointer + 1] = (char)((nJmpLength >> 16) & 0xff);
                    m_pchOutputCode[m_pSymbolQueryList[nCount].m_nLocationPointer + 2] = (char)((nJmpLength >> 8) & 0xff);
                    m_pchOutputCode[m_pSymbolQueryList[nCount].m_nLocationPointer + 3] = (char)(nJmpLength & 0xff);

                    bMatch = TRUE;
                }

                nLabel = m_pSymbolLabelList[nLabel].m_nNextEntry;
            }

            if (bMatch == FALSE)
            {
                CExoString sSymbolName = GetFunctionNameFromSymbolSubTypes(m_pSymbolQueryList[nCount].m_nSubType1, m_pSymbolQueryList[nCount].m_nSubType2);
                if (sSymbolName == "")
                {
                    return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, NULL);
                }
                return OutputIdentifierError(sFunctionName, STRREF_CSCRIPTCOMPILER_ERROR_UNDEFINED_IDENTIFIER);
            }
        }
    }

    return 0;
}

void CScriptCompiler::ResolveDebuggingInformation()
{
    m_nResolvedDebugLines = 0;

    int nLocation = CSCRIPTCOMPILER_BINARY_SCRIPT_HEADER;
    while (nLocation < m_nFinalBinarySize)
    {
        BOOL bFound = FALSE;
        for (int nCount = m_nMaxPredefinedIdentifierId; bFound == FALSE && nCount <= m_nOccupiedIdentifiers; ++nCount)
        {
            if (nLocation == m_pcIdentifierList[nCount].m_nBinaryDestinationStart)
            {
                ResolveDebuggingInformationForIdentifier(nCount);
                nLocation = m_pcIdentifierList[nCount].m_nBinaryDestinationFinish;
                bFound = TRUE;
            }
        }

        if (bFound == FALSE)
        {
            nLocation = m_nFinalBinarySize;
        }
    }
}

int CScriptCompiler::WriteResolvedOutput()
{
    if (m_pchResolvedOutput == NULL || m_nResolvedOutputSize < m_nFinalBinarySize)
    {
        if (m_pchResolvedOutput != NULL)
        {
            delete[] m_pchResolvedOutput;
        }
        m_pchResolvedOutput = new char[m_nFinalBinarySize * 2];
        m_nResolvedOutputSize = m_nFinalBinarySize;
    }

    memset(m_pchResolvedOutput, 0, m_nResolvedOutputSize);
    memcpy(m_pchResolvedOutput, m_pchOutputCode, CSCRIPTCOMPILER_BINARY_SCRIPT_HEADER);

    for (int nCount = m_nMaxPredefinedIdentifierId; nCount < m_nOccupiedIdentifiers; ++nCount)
    {
        if (m_pcIdentifierList[nCount].m_nBinaryDestinationStart != -1)
        {
            memcpy(m_pchResolvedOutput + m_pcIdentifierList[nCount].m_nBinaryDestinationStart,
                   m_pchOutputCode + m_pcIdentifierList[nCount].m_nBinarySourceStart,
                   m_pcIdentifierList[nCount].m_nBinaryDestinationFinish -
                   m_pcIdentifierList[nCount].m_nBinaryDestinationStart);
        }
    }

    memcpy(m_pchOutputCode, m_pchResolvedOutput, m_nFinalBinarySize);
    m_nOutputCodeLength = m_nFinalBinarySize;

    return 0;
}

int CScriptCompiler::WriteDebuggerOutputToFile(const CExoString& sFileName)
{
    if (m_nGenerateDebuggerOutput != 0)
    {
        if (m_pchDebuggerOutput == NULL)
        {
            m_nDebuggerOutputSize = CSCRIPTCOMPILER_DEBUGGER_OUTPUT_BLOCK_SIZE;
            m_pchDebuggerOutput = new char[m_nDebuggerOutputSize];
        }

        int nSize = 49;
        int nTypeLength = 5;
        int nCount;
        int nCount2;
        for (nCount = 0; nCount < m_nDebugFiles; ++nCount)
        {
            nSize += 5 + m_psDebugFileNames[nCount].GetLength();
        }
        for (nCount = 0; nCount < m_nMaxStructures; ++nCount)
        {
            nSize += 6 + m_pcStructList[nCount].m_psName.GetLength();
            for (nCount2 = m_pcStructList[nCount].m_nFieldStart; nCount2 <= m_pcStructList[nCount].m_nFieldEnd; ++nCount2)
            {
                nSize += 5 + nTypeLength + m_pcStructFieldList[nCount2].m_psVarName.GetLength();
            }
        }
        for (nCount = m_nMaxPredefinedIdentifierId; nCount < m_nOccupiedIdentifiers; ++nCount)
        {
            nSize += 26 + nTypeLength + m_pcIdentifierList[nCount].m_psIdentifier.GetLength();
            for (nCount2 = 0; nCount2 < m_pcIdentifierList[nCount].m_nParameters; ++nCount2)
            {
                nSize += 4 + nTypeLength;
            }
        }
        for (nCount = 0; nCount < m_nResolvedDebugVars; ++nCount)
        {
            int nVar = m_aDebugVarOrder[nCount];
            if (m_aDebugVarResolved[nVar] == TRUE)
            {
                nSize += 31 + nTypeLength + m_aDebugVarName[nVar].GetLength();
            }
        }
        for (nCount = 0; nCount < m_nResolvedDebugLines; ++nCount)
        {
            int nLine = m_aDebugLineOrder[nCount];
            if (m_aDebugLineResolved[nLine] == TRUE)
            {
                nSize += 30;
            }
        }

        if (nSize >= m_nDebuggerOutputSize)
        {
            if (nSize < m_nDebuggerOutputSize * 2)
            {
                m_nDebuggerOutputSize = m_nDebuggerOutputSize * 2;
            }
            else
            {
                m_nDebuggerOutputSize = nSize * 2;
            }
            if (m_pchDebuggerOutput != NULL)
            {
                delete[] m_pchDebuggerOutput;
            }
            m_pchDebuggerOutput = new char[m_nDebuggerOutputSize];
        }

        int nOutputCount;
        int nOutputCount2;
        sprintf(m_pchDebuggerOutput, "NDB V1.0\n");
        m_nDebuggerOutputLength = 9;
        sprintf(m_pchDebuggerOutput + m_nDebuggerOutputLength, "%07d %07d %07d %07d %07d\n", m_nDebugFiles, m_nMaxStructures,
                m_nOccupiedIdentifiers - m_nMaxPredefinedIdentifierId, m_nResolvedDebugVars, m_nResolvedDebugLines);
        m_nDebuggerOutputLength += 40;

        for (nOutputCount = 0; nOutputCount < m_nDebugFiles; ++nOutputCount)
        {
            if (m_psDebugFileNames[nOutputCount] == sFileName)
            {
                sprintf(m_pchDebuggerOutput + m_nDebuggerOutputLength, "N%02d %s\n", nOutputCount, m_psDebugFileNames[nOutputCount].CStr());
            }
            else
            {
                sprintf(m_pchDebuggerOutput + m_nDebuggerOutputLength, "n%02d %s\n", nOutputCount, m_psDebugFileNames[nOutputCount].CStr());
            }
            m_nDebuggerOutputLength += 5 + m_psDebugFileNames[nOutputCount].GetLength();
        }

        for (nOutputCount = 0; nOutputCount < m_nMaxStructures; ++nOutputCount)
        {
            sprintf(m_pchDebuggerOutput + m_nDebuggerOutputLength, "s %02d %s\n",
                    m_pcStructList[nOutputCount].m_nFieldEnd - m_pcStructList[nOutputCount].m_nFieldStart + 1, m_pcStructList[nOutputCount].m_psName.CStr());
            m_nDebuggerOutputLength += 6 + m_pcStructList[nOutputCount].m_psName.GetLength();

            for (nOutputCount2 = m_pcStructList[nOutputCount].m_nFieldStart; nOutputCount2 <= m_pcStructList[nOutputCount].m_nFieldEnd; ++nOutputCount2)
            {
                CExoString sType = GenerateDebuggerTypeAbbreviation((unsigned char)m_pcStructFieldList[nOutputCount2].m_pchType, m_pcStructFieldList[nOutputCount2].m_psStructureName);
                sprintf(m_pchDebuggerOutput + m_nDebuggerOutputLength, "sf %s %s\n", sType.CStr(), m_pcStructFieldList[nOutputCount2].m_psVarName.CStr());
                m_nDebuggerOutputLength += 5 + sType.GetLength() + m_pcStructFieldList[nOutputCount2].m_psVarName.GetLength();
            }
        }

        for (nOutputCount = m_nMaxPredefinedIdentifierId; nOutputCount < m_nOccupiedIdentifiers; ++nOutputCount)
        {
            CExoString sType = GenerateDebuggerTypeAbbreviation(m_pcIdentifierList[nOutputCount].m_nReturnType, m_pcIdentifierList[nOutputCount].m_psStructureReturnName);
            sprintf(m_pchDebuggerOutput + m_nDebuggerOutputLength, "f %08x %08x %03d %s %s\n", m_pcIdentifierList[nOutputCount].m_nBinaryDestinationStart,
                    m_pcIdentifierList[nOutputCount].m_nBinaryDestinationFinish, m_pcIdentifierList[nOutputCount].m_nParameters, sType.CStr(),
                    m_pcIdentifierList[nOutputCount].m_psIdentifier.CStr());
            m_nDebuggerOutputLength += 26 + sType.GetLength() + m_pcIdentifierList[nOutputCount].m_psIdentifier.GetLength();

            for (nOutputCount2 = 0; nOutputCount2 < m_pcIdentifierList[nOutputCount].m_nParameters; ++nOutputCount2)
            {
                CExoString sParameterType = GenerateDebuggerTypeAbbreviation(m_pcIdentifierList[nOutputCount].m_pchParameters[nOutputCount2],
                                                                             m_pcIdentifierList[nOutputCount].m_psStructureParameterNames[nOutputCount2]);
                sprintf(m_pchDebuggerOutput + m_nDebuggerOutputLength, "fp %s\n", sParameterType.CStr());
                m_nDebuggerOutputLength += 4 + sParameterType.GetLength();
            }
        }

        for (nOutputCount = 0; nOutputCount < m_nResolvedDebugVars; ++nOutputCount)
        {
            int nVar = m_aDebugVarOrder[nOutputCount];
            if (m_aDebugVarResolved[nVar] == TRUE)
            {
                CExoString sType = GenerateDebuggerTypeAbbreviation(m_aDebugVarType[nVar], m_aDebugVarStructure[nVar]);
                sprintf(m_pchDebuggerOutput + m_nDebuggerOutputLength, "v %08x %08x %08x %s %s\n", m_aDebugVarStart[nVar], m_aDebugVarEnd[nVar],
                        m_aDebugVarLocation[nVar], sType.CStr(), m_aDebugVarName[nVar].CStr());
                m_nDebuggerOutputLength += 31 + sType.GetLength() + m_aDebugVarName[nVar].GetLength();
            }
        }

        for (nOutputCount = 0; nOutputCount < m_nResolvedDebugLines; ++nOutputCount)
        {
            int nLine = m_aDebugLineOrder[nOutputCount];
            if (m_aDebugLineResolved[nLine] == TRUE)
            {
                sprintf(m_pchDebuggerOutput + m_nDebuggerOutputLength, "l%02d %07d %08x %08x\n", m_aDebugLineFile[nLine], m_aDebugLineNumber[nLine],
                        m_aDebugLineStart[nLine], m_aDebugLineEnd[nLine]);
                m_nDebuggerOutputLength += 30;
            }
        }

        CExoString sModifiedFileName;
        sModifiedFileName.Format("%s:%s", m_sOutputAlias.CStr(), sFileName.CStr());

        CExoFile* pFile = new CExoFile(sModifiedFileName, RESTYPE_NDB, CExoFile::ACCESSMODE_WRITE, FALSE, FALSE);
        if (!pFile->FileOpened())
        {
            delete pFile;
            return STRREF_CSCRIPTCOMPILER_ERROR_UNABLE_TO_OPEN_FILE_FOR_WRITING;
        }

        pFile->Write(m_pchDebuggerOutput, 1, m_nDebuggerOutputLength);
        delete pFile;

        if (m_bAutomaticCleanUpAfterCompiles == TRUE)
        {
            CExoString sDirectoryFileName;
            sDirectoryFileName.Format("%s:", m_sOutputAlias.CStr());
            g_pExoResMan->UpdateResourceDirectory(sDirectoryFileName.CStr());

            if (m_pchDebuggerOutput != NULL)
            {
                delete[] m_pchDebuggerOutput;
            }
            m_pchDebuggerOutput = NULL;
            m_nDebuggerOutputSize = 0;
        }
        m_nDebuggerOutputLength = 0;
    }

    return 0;
}

void CScriptCompiler::InitializeFinalCode()
{
    if (m_pchOutputCode == NULL)
    {
        m_pchOutputCode = new char[CSCRIPTCOMPILER_OUTPUT_CODE_BLOCK_SIZE];
        m_nOutputCodeSize = CSCRIPTCOMPILER_OUTPUT_CODE_BLOCK_SIZE;
    }

    sprintf(m_pchOutputCode, "NCS V1.0");
    m_nBinaryCodeLength = CSCRIPTCOMPILER_BINARY_SCRIPT_HEADER;

    if (m_nCompileSymbolicOutput == 0)
    {
        m_nOutputCodeLength = CSCRIPTCOMPILER_BINARY_SCRIPT_HEADER;
    }
    else
    {
        m_nOutputCodeLength = CSCRIPTCOMPILER_SYMBOLIC_SCRIPT_HEADER;
    }
}

void CScriptCompiler::FinalizeFinalCode()
{
    if (m_nCompileSymbolicOutput == 0)
    {
        m_pchOutputCode[8] = 'B';
        m_pchOutputCode[9] = (char) ((m_nOutputCodeLength >> 24) & 0xff);
        m_pchOutputCode[10] = (char) ((m_nOutputCodeLength >> 16) & 0xff);
        m_pchOutputCode[11] = (char) ((m_nOutputCodeLength >> 8) & 0xff);
        m_pchOutputCode[12] = (char) (m_nOutputCodeLength & 0xff);
    }
    else
    {
        sprintf(m_pchOutputCode + 8, "T %08x\n", m_nOutputCodeLength);
        m_pchOutputCode[19] = '\n';
    }
}

int CScriptCompiler::WriteFinalCodeToFile(const CExoString& sFileName)
{
    CExoString sModifiedFileName;
    sModifiedFileName.Format("%s:%s", m_sOutputAlias.CStr(), sFileName.CStr());

    CExoFile* pFile = new CExoFile(sModifiedFileName, RESTYPE_NCS, CExoFile::ACCESSMODE_WRITE, FALSE, FALSE);

    if (!pFile->FileOpened())
    {
        delete pFile;
        return STRREF_CSCRIPTCOMPILER_ERROR_UNABLE_TO_OPEN_FILE_FOR_WRITING;
    }

    pFile->Write(m_pchOutputCode, 1, m_nOutputCodeLength);
    delete pFile;

    if (m_bAutomaticCleanUpAfterCompiles == TRUE)
    {
        CExoString sDirectoryFileName;
        sDirectoryFileName.Format("%s:", m_sOutputAlias.CStr());
        g_pExoResMan->UpdateResourceDirectory(sDirectoryFileName.CStr());

        if (m_pchOutputCode != NULL)
        {
            delete[] m_pchOutputCode;
        }
        m_pchOutputCode = NULL;
        m_nOutputCodeLength = 0;
    }

    return 0;
}

void CScriptCompiler::ClearUserDefinedIdentifiers()
{
    for (int nCount = m_nOccupiedIdentifiers - 1; nCount >= m_nMaxPredefinedIdentifierId; --nCount)
    {
        HashManagerDelete(CSCRIPTCOMPILER_HASH_IDENTIFIER, nCount);

        m_pcIdentifierList[nCount].m_psIdentifier = "";
        m_pcIdentifierList[nCount].m_nIdentifierLength = 0;
        m_pcIdentifierList[nCount].m_nNameHash = 0;
        m_pcIdentifierList[nCount].m_nIdentifierType = 0;
        m_pcIdentifierList[nCount].m_nReturnType = 0;
        m_pcIdentifierList[nCount].m_bImplementationInPlace = FALSE;
        m_pcIdentifierList[nCount].m_psStructureReturnName = "";

        m_pcIdentifierList[nCount].m_psStringData = "";
        m_pcIdentifierList[nCount].m_nIntegerData = 0;
        m_pcIdentifierList[nCount].m_fFloatData = 0.0f;

        m_pcIdentifierList[nCount].m_nIdIdentifier = -1;
        m_pcIdentifierList[nCount].m_nParameters = 0;
        m_pcIdentifierList[nCount].m_nNonOptionalParameters = 0;
        m_pcIdentifierList[nCount].m_nParameterSpace = 0;

        if (m_pcIdentifierList[nCount].m_pchParameters != NULL)
        {
            delete[] m_pcIdentifierList[nCount].m_pchParameters;
            m_pcIdentifierList[nCount].m_pchParameters = NULL;
        }
        if (m_pcIdentifierList[nCount].m_psStructureParameterNames != NULL)
        {
            delete[] m_pcIdentifierList[nCount].m_psStructureParameterNames;
            m_pcIdentifierList[nCount].m_psStructureParameterNames = NULL;
        }
        if (m_pcIdentifierList[nCount].m_pbOptionalParameters != NULL)
        {
            delete[] m_pcIdentifierList[nCount].m_pbOptionalParameters;
            m_pcIdentifierList[nCount].m_pbOptionalParameters = NULL;
        }
        if (m_pcIdentifierList[nCount].m_pnOptionalParameterIntegerData != NULL)
        {
            delete[] m_pcIdentifierList[nCount].m_pnOptionalParameterIntegerData;
            m_pcIdentifierList[nCount].m_pnOptionalParameterIntegerData = NULL;
        }
        if (m_pcIdentifierList[nCount].m_pfOptionalParameterFloatData != NULL)
        {
            delete[] m_pcIdentifierList[nCount].m_pfOptionalParameterFloatData;
            m_pcIdentifierList[nCount].m_pfOptionalParameterFloatData = NULL;
        }
        if (m_pcIdentifierList[nCount].m_psOptionalParameterStringData != NULL)
        {
            delete[] m_pcIdentifierList[nCount].m_psOptionalParameterStringData;
            m_pcIdentifierList[nCount].m_psOptionalParameterStringData = NULL;
        }
        if (m_pcIdentifierList[nCount].m_poidOptionalParameterObjectData != NULL)
        {
            delete[] m_pcIdentifierList[nCount].m_poidOptionalParameterObjectData;
            m_pcIdentifierList[nCount].m_poidOptionalParameterObjectData = NULL;
        }
        if (m_pcIdentifierList[nCount].m_pfOptionalParameterVectorData != NULL)
        {
            delete[] m_pcIdentifierList[nCount].m_pfOptionalParameterVectorData;
            m_pcIdentifierList[nCount].m_pfOptionalParameterVectorData = NULL;
        }

        m_pcIdentifierList[nCount].m_nBinarySourceStart = -1;
        m_pcIdentifierList[nCount].m_nBinarySourceFinish = -1;
        m_pcIdentifierList[nCount].m_nBinaryDestinationStart = -1;
        m_pcIdentifierList[nCount].m_nBinaryDestinationFinish = -1;
    }

    m_nOccupiedIdentifiers = m_nMaxPredefinedIdentifierId;
}

void CScriptCompiler::ClearAllSymbolLists()
{
    if (m_pSymbolQueryList != NULL)
    {
        delete[] m_pSymbolQueryList;
        m_pSymbolQueryList = NULL;
    }
    m_nSymbolQueryListSize = 0;
    m_nSymbolQueryList = 0;

    if (m_pSymbolLabelList != NULL)
    {
        delete[] m_pSymbolLabelList;
        m_pSymbolLabelList = NULL;
    }
    m_nSymbolLabelListSize = 0;
    m_nSymbolLabelList = 0;
}

int CScriptCompiler::GetIdentifierByName(const CExoString& sIdentifierName)
{
    unsigned long nNameHash = HashString(sIdentifierName);
    unsigned long nSlot = nNameHash % CSCRIPTCOMPILER_HASH_ENTRIES;
    unsigned long nLastSlot = (nNameHash + CSCRIPTCOMPILER_HASH_INDEX_MASK) & CSCRIPTCOMPILER_HASH_INDEX_MASK;

    while (TRUE)
    {
        if (m_pcHashTable[nSlot].m_nHash == nNameHash && m_pcHashTable[nSlot].m_nIdentifierType == CSCRIPTCOMPILER_HASH_IDENTIFIER)
        {
            int nIndex = m_pcHashTable[nSlot].m_nIndex;
            if (m_pcIdentifierList[nIndex].m_psIdentifier == sIdentifierName)
            {
                return nIndex;
            }
        }

        if (m_pcHashTable[nSlot].m_nIdentifierType == 0 || nLastSlot == nSlot)
        {
            break;
        }

        nSlot = (nSlot + 1) & CSCRIPTCOMPILER_HASH_INDEX_MASK;
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNDEFINED_IDENTIFIER;
}

void CScriptCompiler::AddVariableToStack(int nVariableType, CExoString* psVariableTypeName, BOOL bGenerateCode)
{
    if (nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT ||
        nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT ||
        nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING ||
        nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT ||
        (nVariableType >= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 &&
         nVariableType <= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9))
    {
        int nStackType = 0;
        if (nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
        {
            nStackType = VM_STACK_INTEGER;
        }
        else if (nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
        {
            nStackType = VM_STACK_FLOAT;
        }
        else if (nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING)
        {
            nStackType = VM_STACK_STRING;
        }
        else if (nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT)
        {
            nStackType = VM_STACK_OBJECT;
        }
        else if (nVariableType >= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 &&
                 nVariableType <= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9)
        {
            nStackType = VM_STACK_ENGINE_STRUCTURE_FIRST + (nVariableType - CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0);
        }

        m_pchStackTypes[m_nStackCurrentDepth] = (char)nStackType;
        m_nStackCurrentDepth++;

        if (bGenerateCode == TRUE)
        {
            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_RSADD;
                m_pchOutputCode[m_nOutputCodeLength + 1] = (char)nStackType;
                m_nOutputCodeLength += 2;
            }
            else
            {
                PrintBinaryAddress();
                if (nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RSADDI\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 7;
                }
                else if (nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RSADDF\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 7;
                }
                else if (nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING)
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RSADDS\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 7;
                }
                else if (nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT)
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RSADDO\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 7;
                }
                else if (nVariableType >= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 &&
                         nVariableType <= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9)
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                            "RSADDP%1d\n", nVariableType - CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0);
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 8;
                }
            }
            m_nBinaryCodeLength += 2;
        }
    }
    else if (nVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
    {
        AddStructureToStack(*psVariableTypeName, bGenerateCode);
    }
}

void CScriptCompiler::AddToSymbolTableVarStack(int nOccupiedIdentifier, int nStackCurrentDepth, int nGlobalVariableSize)
{
    if (m_nCompileSymbolicOutput != 0)
    {
        sprintf(m_pchOutputCode + m_nOutputCodeLength, "Var In! %s at %08x:Loc %05d\n", m_pcVarStackList[nOccupiedIdentifier].m_psVarName.CStr(),
                m_nBinaryCodeLength, nStackCurrentDepth * 4 - nGlobalVariableSize);
        m_nOutputCodeLength += strlen(m_pcVarStackList[nOccupiedIdentifier].m_psVarName.CStr()) + 31;

        if (m_pcVarStackList[nOccupiedIdentifier].m_nVarType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "Var Type: t%s\n", m_pcVarStackList[nOccupiedIdentifier].m_sVarStructureName.CStr());
            m_nOutputCodeLength += strlen(m_pcVarStackList[nOccupiedIdentifier].m_sVarStructureName.CStr()) + 12;
        }
        else if (m_pcVarStackList[nOccupiedIdentifier].m_nVarType >= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 &&
                 m_pcVarStackList[nOccupiedIdentifier].m_nVarType <= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9)
        {
            char chType = (char)(m_pcVarStackList[nOccupiedIdentifier].m_nVarType - CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 + '0');
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "Var Type: e%c\n", chType);
            m_nOutputCodeLength += 13;
        }
        else
        {
            char chType = 'i';
            if (m_pcVarStackList[nOccupiedIdentifier].m_nVarType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
            {
                chType = 'f';
            }
            else if (m_pcVarStackList[nOccupiedIdentifier].m_nVarType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT)
            {
                chType = 'o';
            }
            else if (m_pcVarStackList[nOccupiedIdentifier].m_nVarType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING)
            {
                chType = 's';
            }
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "Var Type: %c\n", chType);
            m_nOutputCodeLength += 12;
        }
    }

    if (m_nGenerateDebuggerOutput != 0)
    {
        if (m_aDebugVarType.GetSize() == m_nDebugVars)
        {
            int nNewSize = m_aDebugVarType.GetSize() * 2;
            if (nNewSize <= 16)
            {
                nNewSize = 16;
            }
            m_aDebugVarType.SetSize(nNewSize);
            m_aDebugVarName.SetSize(nNewSize);
            m_aDebugVarStructure.SetSize(nNewSize);
            m_aDebugVarLocation.SetSize(nNewSize);
            m_aDebugVarStart.SetSize(nNewSize);
            m_aDebugVarEnd.SetSize(nNewSize);
            m_aDebugVarResolved.SetSize(nNewSize);
            m_aDebugVarOrder.SetSize(nNewSize);
        }

        m_aDebugVarType[m_nDebugVars] = m_pcVarStackList[nOccupiedIdentifier].m_nVarType;
        m_aDebugVarName[m_nDebugVars] = m_pcVarStackList[nOccupiedIdentifier].m_psVarName;
        if (m_pcVarStackList[nOccupiedIdentifier].m_nVarType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
        {
            m_aDebugVarStructure[m_nDebugVars] = m_pcVarStackList[nOccupiedIdentifier].m_sVarStructureName;
        }
        m_aDebugVarLocation[m_nDebugVars] = nStackCurrentDepth * 4 - nGlobalVariableSize;
        m_aDebugVarStart[m_nDebugVars] = m_nBinaryCodeLength;
        m_aDebugVarEnd[m_nDebugVars] = -1;
        m_aDebugVarResolved[m_nDebugVars] = FALSE;
        m_aDebugVarOrder[m_nDebugVars] = -1;
        ++m_nDebugVars;
    }
}

int CScriptCompiler::AddSymbolToQueryList(int nLocationPointer, int nSymbolType, int nSymbolSubType1, int nSymbolSubType2)
{
    if (m_nSymbolQueryListSize == m_nSymbolQueryList)
    {
        m_nSymbolQueryListSize += CSCRIPTCOMPILER_SYMBOL_LIST_GROW_SIZE;
        CScriptCompilerSymbolTableEntry* pNewSymbolQueryList = new CScriptCompilerSymbolTableEntry[m_nSymbolQueryListSize];

        if (m_pSymbolQueryList != NULL)
        {
            for (int nCount = 0; nCount < m_nSymbolQueryList; ++nCount)
            {
                pNewSymbolQueryList[nCount].m_nType = m_pSymbolQueryList[nCount].m_nType;
                pNewSymbolQueryList[nCount].m_nSubType1 = m_pSymbolQueryList[nCount].m_nSubType1;
                pNewSymbolQueryList[nCount].m_nSubType2 = m_pSymbolQueryList[nCount].m_nSubType2;
                pNewSymbolQueryList[nCount].m_nLocationPointer = m_pSymbolQueryList[nCount].m_nLocationPointer;
                pNewSymbolQueryList[nCount].m_nNextEntry = m_pSymbolQueryList[nCount].m_nNextEntry;
            }
            delete[] m_pSymbolQueryList;
        }
        m_pSymbolQueryList = pNewSymbolQueryList;
    }

    m_pSymbolQueryList[m_nSymbolQueryList].m_nType = nSymbolType;
    m_pSymbolQueryList[m_nSymbolQueryList].m_nSubType1 = nSymbolSubType1;
    m_pSymbolQueryList[m_nSymbolQueryList].m_nSubType2 = nSymbolSubType2;
    m_pSymbolQueryList[m_nSymbolQueryList].m_nLocationPointer = nLocationPointer;
    ++m_nSymbolQueryList;

    return 0;
}

void CScriptCompiler::PrintBinaryAddress()
{
    sprintf(m_pchOutputCode + m_nOutputCodeLength, "  %08x   ", m_nBinaryCodeLength);
}

int CScriptCompiler::ValidateLocationOfIdentifier(const CExoString& sFunctionName)
{
    int nIdentifier = GetIdentifierByName(sFunctionName);
    if (nIdentifier < 0)
    {
        return OutputIdentifierError(sFunctionName, nIdentifier);
    }

    if (m_pcIdentifierList[nIdentifier].m_nBinaryDestinationStart != -1)
    {
        return 0;
    }

    int nFunctionSize = m_pcIdentifierList[nIdentifier].m_nBinarySourceFinish -
                            m_pcIdentifierList[nIdentifier].m_nBinarySourceStart;

    m_pcIdentifierList[nIdentifier].m_nBinaryDestinationStart = m_nFinalBinarySize;
    m_pcIdentifierList[nIdentifier].m_nBinaryDestinationFinish = m_nFinalBinarySize + nFunctionSize;
    m_nFinalBinarySize += nFunctionSize;

    CExoString sNewFunctionName;
    for (int nCount = 0; nCount < m_nSymbolQueryList; ++nCount)
    {
        if (m_pSymbolQueryList[nCount].m_nLocationPointer >= m_pcIdentifierList[nIdentifier].m_nBinarySourceStart &&
            m_pSymbolQueryList[nCount].m_nLocationPointer < m_pcIdentifierList[nIdentifier].m_nBinarySourceFinish)
        {
            if (m_pSymbolQueryList[nCount].m_nType == CSCRIPTCOMPILER_SYMBOL_FUNCTION_ENTRY)
            {
                sNewFunctionName = GetFunctionNameFromSymbolSubTypes(m_pSymbolQueryList[nCount].m_nSubType1, m_pSymbolQueryList[nCount].m_nSubType2);
                int nReturnValue = ValidateLocationOfIdentifier(sNewFunctionName);
                if (nReturnValue < 0)
                {
                    return nReturnValue;
                }
            }
        }
    }

    return 0;
}

int CScriptCompiler::OutputIdentifierError(const CExoString& sFunctionName, int nError, int nFileStackDrop)
{
    STR_RES strRes;
    g_pExoBase->GetTlkTable()->Fetch(-nError, strRes, 0, FALSE, TRUE);

    int nFile = m_nCompileFileLevel - nFileStackDrop;
    if (nFile < 0)
    {
        nFile = 0;
    }
    CExoString* psFileName = &m_pcIncludeFileStack[nFile].m_sFileName;
    CExoString sErrorText;
    sErrorText.Format("%s (%s)", strRes.m_sString.CStr(), sFunctionName.CStr());

    OutputError(nError, psFileName, 0, sErrorText);
    return STRREF_CSCRIPTCOMPILER_ERROR_REPORTED;
}

CExoString CScriptCompiler::GetFunctionNameFromSymbolSubTypes(int nSubType1, int nSubType2)
{
    CExoString sFunctionName;

    if (nSubType1 == 0 && nSubType2 != 0)
    {
        if (nSubType2 == 2)
        {
            if (m_bCompileConditionalFile == FALSE)
            {
                sFunctionName = "main";
            }
            else
            {
                sFunctionName = "StartingConditional";
            }
        }
        else
        {
            sFunctionName = "#globals";
        }
    }
    else if (nSubType1 != 0 && nSubType2 == 0)
    {
        sFunctionName = m_pcIdentifierList[(unsigned long)nSubType1].m_psIdentifier;
    }
    else
    {
        sFunctionName = "";
    }

    return sFunctionName;
}

void CScriptCompiler::InitializeSwitchLabelList()
{
    m_bSwitchLabelDefault = FALSE;
    m_nSwitchLabelNumber = 0;
    m_nSwitchLabelArraySize = CSCRIPTCOMPILER_SWITCH_LABEL_ARRAY_SIZE;
    m_pnSwitchLabelStatements = new int[m_nSwitchLabelArraySize];
}

int CScriptCompiler::TraverseTreeForSwitchLabels(CScriptParseTreeNode* pNode)
{
    if (pNode == NULL || pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SWITCH_BLOCK)
    {
        return 0;
    }

    int nReturnValue = TraverseTreeForSwitchLabels(pNode->pLeft);
    if (nReturnValue < 0)
    {
        return nReturnValue;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_DEFAULT)
    {
        if (m_bSwitchLabelDefault == TRUE)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_MULTIPLE_DEFAULT_STATEMENTS_WITHIN_SWITCH, pNode);
        }
        m_bSwitchLabelDefault = TRUE;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CASE)
    {
        int nCaseValue;

        if (pNode->pLeft != NULL &&
            pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_NEGATION &&
            pNode->pLeft->pLeft != NULL &&
            pNode->pLeft->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_INTEGER)
        {
            nCaseValue = -pNode->pLeft->pLeft->nIntegerData;
        }
        else if (pNode->pLeft != NULL &&
                 pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_INTEGER)
        {
            nCaseValue = pNode->pLeft->nIntegerData;
        }
        else
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_CASE_PARAMETER_NOT_A_CONSTANT_INTEGER, pNode);
        }

        int nCount;
        for (nCount = 0; nCount < m_nSwitchLabelNumber; nCount++)
        {
            if (m_pnSwitchLabelStatements[nCount] == nCaseValue)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_MULTIPLE_CASE_CONSTANT_STATEMENTS_WITHIN_SWITCH, pNode);
            }
        }

        if (m_nSwitchLabelNumber >= m_nSwitchLabelArraySize)
        {
            int* pnNewSwitchLabelStatements = new int[m_nSwitchLabelArraySize * 2];
            for (nCount = 0; nCount < m_nSwitchLabelNumber; nCount++)
            {
                pnNewSwitchLabelStatements[nCount] = m_pnSwitchLabelStatements[nCount];
            }
            m_nSwitchLabelArraySize *= 2;
            if (m_pnSwitchLabelStatements != NULL)
            {
                delete[] m_pnSwitchLabelStatements;
            }
            m_pnSwitchLabelStatements = pnNewSwitchLabelStatements;
        }

        m_pnSwitchLabelStatements[m_nSwitchLabelNumber] = nCaseValue;
        m_nSwitchLabelNumber++;

        int nStackElementsDown = -4;
        int nSize = 4;
        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_CPTOPSP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = CSCRIPTCOMPILER_AUXCODE_TYPE_VOID;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackElementsDown >> 24) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackElementsDown >> 16) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackElementsDown >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackElementsDown & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 6] = (char)((nSize >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 7] = (char)(nSize & 0xff);
            m_nOutputCodeLength += 8;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "CPTOPSP %08x,%04x\n", nStackElementsDown, nSize);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 22;
        }
        m_nBinaryCodeLength += 8;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_CONST;
            m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_INTEGER;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nCaseValue >> 24) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nCaseValue >> 16) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nCaseValue >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nCaseValue & 0xff);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "CONSTI %08x\n", nCaseValue);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 16;
        }
        m_nBinaryCodeLength += 6;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_EQUAL;
            m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_INTEGER;
            m_nOutputCodeLength += 2;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "EQUALII\n");
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 8;
        }
        m_nBinaryCodeLength += 2;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JNZ;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;

            AddSymbolToQueryList(m_nOutputCodeLength + 2, CSCRIPTCOMPILER_SYMBOL_SWITCH_CASE, nCaseValue, m_nSwitchIdentifier);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JNZ _SC_%08x_%08x\n", nCaseValue, m_nSwitchIdentifier);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 26;
        }
        m_nBinaryCodeLength += 6;
    }

    nReturnValue = TraverseTreeForSwitchLabels(pNode->pRight);
    if (nReturnValue < 0)
    {
        return nReturnValue;
    }

    return 0;
}

void CScriptCompiler::ClearSwitchLabelList()
{
    if (m_bSwitchLabelDefault == TRUE)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JMP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;

            AddSymbolToQueryList(m_nOutputCodeLength + 2, CSCRIPTCOMPILER_SYMBOL_SWITCH_DEFAULT, m_nSwitchIdentifier);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JMP _SC_DEFAULT_%08x\n", m_nSwitchIdentifier);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 25;
        }
    }
    else
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JMP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;

            AddSymbolToQueryList(m_nOutputCodeLength + 2, CSCRIPTCOMPILER_SYMBOL_BREAK, m_nSwitchIdentifier);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JMP _BR_%08x\n", m_nSwitchIdentifier);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 17;
        }
    }
    m_nBinaryCodeLength += 6;

    m_bSwitchLabelDefault = FALSE;
    m_nSwitchLabelNumber = 0;
    m_nSwitchLabelArraySize = CSCRIPTCOMPILER_SWITCH_LABEL_ARRAY_SIZE;
    if (m_pnSwitchLabelStatements != NULL)
    {
        delete[] m_pnSwitchLabelStatements;
    }
    m_pnSwitchLabelStatements = NULL;
}

int CScriptCompiler::GenerateIdentifiersFromConstantVariables(CScriptParseTreeNode* pNode)
{
    if (pNode == NULL)
    {
        return 0;
    }

    if (pNode->pLeft != NULL &&
        pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_DECLARATION &&
        pNode->pLeft->pRight != NULL &&
        pNode->pLeft->pRight->pLeft != NULL)
    {
        int nOperation = pNode->pLeft->pLeft->nOperation;
        CScriptParseTreeNode* pVariable = pNode->pLeft->pRight->pLeft;

        m_pcIdentifierList[m_nOccupiedIdentifiers].m_nIdentifierType = 0;
        m_pcIdentifierList[m_nOccupiedIdentifiers].m_psIdentifier = *pVariable->m_psStringData;
        m_pcIdentifierList[m_nOccupiedIdentifiers].m_nNameHash = HashString(pVariable->m_psStringData->CStr());
        m_pcIdentifierList[m_nOccupiedIdentifiers].m_nIdentifierLength = pVariable->m_psStringData->GetLength();
        m_pcIdentifierList[m_nOccupiedIdentifiers].m_nParameters = 0;
        m_pcIdentifierList[m_nOccupiedIdentifiers].m_nNonOptionalParameters = 0;

        if (nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_INT)
        {
            m_pcIdentifierList[m_nOccupiedIdentifiers].m_nReturnType = CSCRIPTCOMPILER_TOKEN_INTEGER_IDENTIFIER;
        }
        else if (nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_FLOAT)
        {
            m_pcIdentifierList[m_nOccupiedIdentifiers].m_nReturnType = CSCRIPTCOMPILER_TOKEN_FLOAT_IDENTIFIER;
        }
        else if (nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_STRING)
        {
            m_pcIdentifierList[m_nOccupiedIdentifiers].m_nReturnType = CSCRIPTCOMPILER_TOKEN_STRING_IDENTIFIER;
        }
        else
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pVariable);
        }

        if (pNode->pRight != NULL &&
            pNode->pRight->pLeft != NULL &&
            pNode->pRight->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_ASSIGNMENT &&
            pNode->pRight->pLeft->pLeft != NULL &&
            pNode->pRight->pLeft->pLeft->pLeft != NULL)
        {
            CScriptParseTreeNode* pConstant = pNode->pRight->pLeft->pLeft->pLeft;

            int nInitializerOperation = pConstant->nOperation;
            int nSign = 1;
            if (nInitializerOperation == CSCRIPTCOMPILER_OPERATION_NEGATION)
            {
                if (nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_STRING)
                {
                    return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_CONST_DECLARATION_TYPE_MISMATCH, pConstant);
                }
                pConstant = pConstant->pLeft;
                nSign = -1;
                nInitializerOperation = pConstant->nOperation;
            }

            if ((nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_INT && nInitializerOperation != CSCRIPTCOMPILER_OPERATION_CONSTANT_INTEGER) ||
                (nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_FLOAT && nInitializerOperation != CSCRIPTCOMPILER_OPERATION_CONSTANT_FLOAT) ||
                (nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_STRING && nInitializerOperation != CSCRIPTCOMPILER_OPERATION_CONSTANT_STRING))
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_CONST_DECLARATION_TYPE_MISMATCH, pConstant);
            }

            if (nInitializerOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_INTEGER)
            {
                m_pcIdentifierList[m_nOccupiedIdentifiers].m_nIntegerData = nSign * pConstant->nIntegerData;
                m_pcIdentifierList[m_nOccupiedIdentifiers].m_psStringData.Format("%d", m_pcIdentifierList[m_nOccupiedIdentifiers].m_nIntegerData);
            }
            else if (nInitializerOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_STRING)
            {
                m_pcIdentifierList[m_nOccupiedIdentifiers].m_psStringData.Format("%s", pConstant->m_psStringData->CStr());
            }
            else if (nInitializerOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_FLOAT)
            {
                m_pcIdentifierList[m_nOccupiedIdentifiers].m_fFloatData = nSign * pConstant->fFloatData;
                if (nSign == -1)
                {
                    m_pcIdentifierList[m_nOccupiedIdentifiers].m_psStringData.Format("-%f", pConstant->fFloatData);
                }
                else
                {
                    m_pcIdentifierList[m_nOccupiedIdentifiers].m_psStringData.Format("%f", pConstant->fFloatData);
                }
            }
        }
        else
        {
            if (nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_INT)
            {
                m_pcIdentifierList[m_nOccupiedIdentifiers].m_nIntegerData = 0;
                m_pcIdentifierList[m_nOccupiedIdentifiers].m_psStringData = "0";
            }
            else if (nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_STRING)
            {
                m_pcIdentifierList[m_nOccupiedIdentifiers].m_psStringData = "";
            }
            else if (nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_FLOAT)
            {
                m_pcIdentifierList[m_nOccupiedIdentifiers].m_fFloatData = 0.0f;
                m_pcIdentifierList[m_nOccupiedIdentifiers].m_psStringData = "0.0f";
            }
        }

        HashManagerAdd(1, m_nOccupiedIdentifiers);
        ++m_nOccupiedIdentifiers;
    }

    int nReturnValue = GenerateIdentifiersFromConstantVariables(pNode->pRight);
    if (nReturnValue < 0)
    {
        return nReturnValue;
    }
    return 0;
}

int CScriptCompiler::GenerateCodeForSwitchLabels(CScriptParseTreeNode* pNode)
{
    int nReturnValue = 0;

    InitializeSwitchLabelList();
    if (pNode != NULL)
    {
        nReturnValue = TraverseTreeForSwitchLabels(pNode->pRight);
    }
    if (nReturnValue < 0)
    {
        return nReturnValue;
    }
    ClearSwitchLabelList();

    if (m_nGenerateDebuggerOutput != 0)
    {
        EndLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
    }

    return 0;
}

void CScriptCompiler::EndLineNumberAtBinaryInstruction(int nFile, int nLineNumber, int nBinaryInstruction)
{
    if (m_nCompileSymbolicOutput != 0)
    {
        sprintf(m_pchOutputCode + m_nOutputCodeLength, "Line %05d Ends Here\n", nLineNumber);
        m_nOutputCodeLength += 21;
    }

    if (m_nLineNumber != nLineNumber || m_nLineNumberFile != nFile)
    {
        m_nLineNumber = -1;
        m_nLineNumberFile = -1;
        m_nLineNumberDepth = 0;
        return;
    }

    if (m_nLineNumberDepth > 1)
    {
        --m_nLineNumberDepth;
        return;
    }

    CExoString* psFileName = m_ppsNodeFileNames[m_nLineNumberFile];
    int nDebugFile = -1;
    for (int nCount = 0; nDebugFile == -1 && nCount < m_nDebugFiles; ++nCount)
    {
        if (strcmp(m_psDebugFileNames[nCount].CStr(), psFileName->CStr()) == 0)
        {
            nDebugFile = nCount;
        }
    }

    if (nDebugFile == -1)
    {
        if (m_nDebugFiles >= CSCRIPTCOMPILER_MAX_DEBUG_FILES)
        {
            return;
        }
        m_psDebugFileNames[m_nDebugFiles] = *psFileName;
        nDebugFile = m_nDebugFiles;
        ++m_nDebugFiles;
    }

    if (m_aDebugLineFile.GetSize() == m_nDebugLines)
    {
        int nNewSize = m_aDebugLineFile.GetSize() * 2;
        if (nNewSize <= 16)
        {
            nNewSize = 16;
        }
        m_aDebugLineFile.SetSize(nNewSize);
        m_aDebugLineNumber.SetSize(nNewSize);
        m_aDebugLineStart.SetSize(nNewSize);
        m_aDebugLineEnd.SetSize(nNewSize);
        m_aDebugLineResolved.SetSize(nNewSize);
        m_aDebugLineOrder.SetSize(nNewSize);
    }

    m_aDebugLineFile[m_nDebugLines] = nDebugFile;
    m_aDebugLineNumber[m_nDebugLines] = nLineNumber;
    m_aDebugLineStart[m_nDebugLines] = m_nLineNumberStart;
    m_aDebugLineEnd[m_nDebugLines] = nBinaryInstruction;
    m_aDebugLineResolved[m_nDebugLines] = FALSE;
    m_aDebugLineOrder[m_nDebugLines] = -1;
    ++m_nDebugLines;
}

int CScriptCompiler::PreVisitGenerateCode(CScriptParseTreeNode* pNode)
{
    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT)
    {
        if (m_nGenerateDebuggerOutput != 0)
        {
            StartLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
        }
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_COMPOUND_STATEMENT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT_NO_DEBUG ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_NON_VOID_EXPRESSION ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_INTEGER_EXPRESSION)
    {
        if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_COMPOUND_STATEMENT)
        {
            ++m_nVarStackRecursionLevel;
        }

        pNode->m_nStackPointer = m_nStackCurrentDepth;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_FUNCTION)
    {
        m_bFunctionImp = FALSE;
        if (pNode->pRight != NULL)
        {
            m_bFunctionImp = TRUE;
        }

        if (m_bFunctionImp == TRUE)
        {
            ++m_nVarStackRecursionLevel;

            m_sFunctionImpName = *pNode->pLeft->pLeft->m_psStringData;

            int nIdentifier = GetIdentifierByName(m_sFunctionImpName);
            if (nIdentifier < 0)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
            }

            m_pcIdentifierList[nIdentifier].m_nBinarySourceStart = m_nBinaryCodeLength;
            m_pcIdentifierList[nIdentifier].m_nBinarySourceFinish = -1;
            m_pcIdentifierList[nIdentifier].m_nBinaryDestinationStart = -1;
            m_pcIdentifierList[nIdentifier].m_nBinaryDestinationFinish = -1;

            if (m_nCompileSymbolicOutput == 0)
            {
                AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_FUNCTION_ENTRY, nIdentifier, 0);
                if (m_sFunctionImpName == (m_bCompileConditionalFile == TRUE ? "StartingConditional" : "main"))
                {
                    AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_FUNCTION_ENTRY, 0, 2);
                }
            }
            else
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength, "FE_%s:\n", m_sFunctionImpName.CStr());
                m_nOutputCodeLength += m_sFunctionImpName.GetLength() + 5;
            }
        }
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_GLOBAL_VARIABLES)
    {
        m_bFunctionImp = FALSE;
        if (pNode->pRight != NULL)
        {
            m_bFunctionImp = TRUE;
        }

        if (m_bFunctionImp == TRUE)
        {
            ++m_nVarStackRecursionLevel;

            if (m_bGlobalVariableDefinition != FALSE)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
            }
            m_bGlobalVariableDefinition = TRUE;

            m_pcIdentifierList[m_nOccupiedIdentifiers].m_psIdentifier = "#globals";
            m_pcIdentifierList[m_nOccupiedIdentifiers].m_nNameHash = HashString("#globals");
            m_pcIdentifierList[m_nOccupiedIdentifiers].m_nIdentifierLength = 8;
            m_pcIdentifierList[m_nOccupiedIdentifiers].m_nBinarySourceStart = m_nBinaryCodeLength;
            m_pcIdentifierList[m_nOccupiedIdentifiers].m_nBinaryDestinationStart = -1;
            m_pcIdentifierList[m_nOccupiedIdentifiers].m_nBinaryDestinationFinish = -1;

            m_pcIdentifierList[m_nOccupiedIdentifiers].m_nParameters = 0;
            m_pcIdentifierList[m_nOccupiedIdentifiers].m_nReturnType = CSCRIPTCOMPILER_TOKEN_VOID_IDENTIFIER;
            HashManagerAdd(1, m_nOccupiedIdentifiers);

            if (m_nCompileSymbolicOutput == 0)
            {
                AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_FUNCTION_ENTRY, m_nOccupiedIdentifiers, 0);
                AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_FUNCTION_ENTRY, 0, 1);
            }
            else
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength, "FE_#globals:\n");
                m_nOutputCodeLength += 13;
            }
        }
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CASE)
    {
        int nCaseValue;

        if (pNode->pLeft != NULL &&
            pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_NEGATION &&
            pNode->pLeft->pLeft != NULL &&
            pNode->pLeft->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_INTEGER)
        {
            nCaseValue = -pNode->pLeft->pLeft->nIntegerData;
        }
        else if (pNode->pLeft != NULL &&
                 pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_INTEGER)
        {
            nCaseValue = pNode->pLeft->nIntegerData;
        }
        else
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_CASE_PARAMETER_NOT_A_CONSTANT_INTEGER, pNode);
        }
        if (m_nCompileSymbolicOutput == 0)
        {
            AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_SWITCH_CASE, nCaseValue, m_nSwitchIdentifier);
        }
        else
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_SC_%08x_%08x:\n", nCaseValue, m_nSwitchIdentifier);
            m_nOutputCodeLength += 23;
        }

        if (m_nSwitchStackDepth + 1 != m_nStackCurrentDepth)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_JUMPING_OVER_DECLARATION_STATEMENTS_CASE_DISALLOWED, pNode);
        }

        return 1;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STRUCTURE_DEFINITION)
    {
        if (m_nStructureDefinition != 0)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }
        m_nStructureDefinition = 1;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ACTION_PARAMETER)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_STORE_STATE;
            m_pchOutputCode[m_nOutputCodeLength + 1] = CSCRIPTCOMPILER_STORE_STATE_RESUME_OFFSET;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((m_nGlobalVariableSize >> 24) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((m_nGlobalVariableSize >> 16) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((m_nGlobalVariableSize >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(m_nGlobalVariableSize & 0xff);

            int nStackSize = m_nStackCurrentDepth * 4 - m_nGlobalVariableSize;
            m_pchOutputCode[m_nOutputCodeLength + 6] = (char)((nStackSize >> 24) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 7] = (char)((nStackSize >> 16) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 8] = (char)((nStackSize >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 9] = (char)(nStackSize & 0xff);
            m_nOutputCodeLength += 10;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "STORE_STATE %08x %08x %08x\n", CSCRIPTCOMPILER_STORE_STATE_RESUME_OFFSET,
                    m_nGlobalVariableSize, m_nStackCurrentDepth * 4 - m_nGlobalVariableSize);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 39;
        }
        m_nBinaryCodeLength += 10;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JMP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            pNode->nIntegerData = m_nOutputCodeLength;
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JMP _X%08x\n", m_nOutputCodeLength);
            pNode->nIntegerData = m_nOutputCodeLength;
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 15;
        }
        m_nBinaryCodeLength += 6;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ACTION)
    {
        if (pNode->pRight != NULL)
        {
            int nActionIdentifier = GetIdentifierByName(*pNode->pRight->m_psStringData);
            if (nActionIdentifier == STRREF_CSCRIPTCOMPILER_ERROR_UNDEFINED_IDENTIFIER)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
            }

            pNode->pRight->nIntegerData = nActionIdentifier;

            if (nActionIdentifier >= m_nMaxPredefinedIdentifierId)
            {
                pNode->nIntegerData = 1;

                int nReturnType;
                CExoString sStructureName = "";
                if (m_pcIdentifierList[nActionIdentifier].m_nReturnType != CSCRIPTCOMPILER_TOKEN_VOID_IDENTIFIER)
                {
                    if (m_pcIdentifierList[nActionIdentifier].m_nReturnType == CSCRIPTCOMPILER_TOKEN_INTEGER_IDENTIFIER)
                    {
                        nReturnType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                    }
                    else if (m_pcIdentifierList[nActionIdentifier].m_nReturnType == CSCRIPTCOMPILER_TOKEN_FLOAT_IDENTIFIER)
                    {
                        nReturnType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;
                    }
                    else if (m_pcIdentifierList[nActionIdentifier].m_nReturnType == CSCRIPTCOMPILER_TOKEN_STRING_IDENTIFIER)
                    {
                        nReturnType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING;
                    }
                    else if (m_pcIdentifierList[nActionIdentifier].m_nReturnType == CSCRIPTCOMPILER_TOKEN_OBJECT_IDENTIFIER)
                    {
                        nReturnType = CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT;
                    }
                    else if (m_pcIdentifierList[nActionIdentifier].m_nReturnType == CSCRIPTCOMPILER_TOKEN_STRUCTURE_IDENTIFIER)
                    {
                        nReturnType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT;
                        sStructureName = m_pcIdentifierList[nActionIdentifier].m_psStructureReturnName;
                    }
                    else if (m_pcIdentifierList[nActionIdentifier].m_nReturnType >= CSCRIPTCOMPILER_TOKEN_ENGINE_STRUCTURE0_IDENTIFIER &&
                             m_pcIdentifierList[nActionIdentifier].m_nReturnType <= CSCRIPTCOMPILER_TOKEN_ENGINE_STRUCTURE9_IDENTIFIER)
                    {
                        nReturnType = CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 +
                                      (m_pcIdentifierList[nActionIdentifier].m_nReturnType - CSCRIPTCOMPILER_TOKEN_ENGINE_STRUCTURE0_IDENTIFIER);
                    }
                    else
                    {
                        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
                    }

                    AddVariableToStack(nReturnType, &sStructureName, TRUE);
                }
            }
            else
            {
                pNode->nIntegerData = 0;
            }

            int nParameters = 0;
            for (CScriptParseTreeNode* pTracePtr = pNode->pLeft; pTracePtr != NULL; pTracePtr = pTracePtr->pLeft)
            {
                ++nParameters;
            }

            int nIdentifier = pNode->pRight->nIntegerData;
            BOOL bMatch = TRUE;
            if (nParameters > m_pcIdentifierList[nIdentifier].m_nParameters)
            {
                bMatch = FALSE;
            }
            if (nParameters < m_pcIdentifierList[nIdentifier].GetNonOptionalParameters())
            {
                bMatch = FALSE;
            }

            if (bMatch == TRUE)
            {
                if (nParameters !=m_pcIdentifierList[nIdentifier].m_nParameters)
                {
                    for (int nCount2 = m_pcIdentifierList[nIdentifier].m_nParameters - 1; nCount2 >= nParameters; --nCount2)
                    {
                        if (m_pcIdentifierList[nIdentifier].m_pbOptionalParameters[nCount2] != TRUE)
                        {
                            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_DECLARATION_DOES_NOT_MATCH_PARAMETERS, pNode);
                        }

                        if (m_pcIdentifierList[nIdentifier].m_pchParameters[nCount2] != CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                            m_pcIdentifierList[nIdentifier].m_pchParameters[nCount2] != CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT &&
                            m_pcIdentifierList[nIdentifier].m_pchParameters[nCount2] != CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING &&
                            m_pcIdentifierList[nIdentifier].m_pchParameters[nCount2] != CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT &&
                            (m_pcIdentifierList[nIdentifier].m_pchParameters[nCount2] != CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT ||
                             m_pcIdentifierList[nIdentifier].m_psStructureParameterNames[nCount2] != "vector"))
                        {
                            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_TYPE_DOES_NOT_HAVE_AN_OPTIONAL_PARAMETER, pNode);
                        }

                        if (m_pcIdentifierList[nIdentifier].m_pchParameters[nCount2] == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
                        {
                            int nIntegerData = m_pcIdentifierList[nIdentifier].m_pnOptionalParameterIntegerData[nCount2];

                            if (m_nCompileSymbolicOutput == 0)
                            {
                                m_pchOutputCode[m_nOutputCodeLength] = VM_CONST;
                                m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_INTEGER;
                                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nIntegerData >> 24) & 0xff);
                                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nIntegerData >> 16) & 0xff);
                                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nIntegerData >> 8) & 0xff);
                                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nIntegerData & 0xff);
                                m_nOutputCodeLength += 6;
                            }
                            else
                            {
                                PrintBinaryAddress();
                                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                        "CONSTI %08x\n", nIntegerData);
                                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 16;
                            }
                            m_nBinaryCodeLength += 6;

                            m_pchStackTypes[m_nStackCurrentDepth] = VM_STACK_INTEGER;
                            ++m_nStackCurrentDepth;
                        }

                        if (m_pcIdentifierList[nIdentifier].m_pchParameters[nCount2] == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
                        {
                            float fFloatData = m_pcIdentifierList[nIdentifier].m_pfOptionalParameterFloatData[nCount2];

                            if (m_nCompileSymbolicOutput == 0)
                            {
                                int* pFloatAsInt = (int*)&fFloatData;
                                m_pchOutputCode[m_nOutputCodeLength] = VM_CONST;
                                m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_FLOAT;
                                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((*pFloatAsInt >> 24) & 0xff);
                                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((*pFloatAsInt >> 16) & 0xff);
                                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((*pFloatAsInt >> 8) & 0xff);
                                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(*pFloatAsInt & 0xff);
                                m_nOutputCodeLength += 6;
                            }
                            else
                            {
                                PrintBinaryAddress();
                                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                        "CONSTF %19.9f\n", fFloatData);
                                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 27;
                            }
                            m_nBinaryCodeLength += 6;

                            m_pchStackTypes[m_nStackCurrentDepth] = VM_STACK_FLOAT;
                            ++m_nStackCurrentDepth;
                        }

                        if (m_pcIdentifierList[nIdentifier].m_pchParameters[nCount2] == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                        {
                            if (m_pcIdentifierList[nIdentifier].m_psStructureParameterNames[nCount2] == "vector")
                            {
                                for (int nCount3 = 0; nCount3 < 3; ++nCount3)
                                {
                                    float fFloatData = m_pcIdentifierList[nIdentifier].m_pfOptionalParameterVectorData[nCount2 * 3 + nCount3];

                                    if (m_nCompileSymbolicOutput == 0)
                                    {
                                        int* pFloatAsInt = (int*)&fFloatData;
                                        m_pchOutputCode[m_nOutputCodeLength] = VM_CONST;
                                        m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_FLOAT;
                                        m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((*pFloatAsInt >> 24) & 0xff);
                                        m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((*pFloatAsInt >> 16) & 0xff);
                                        m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((*pFloatAsInt >> 8) & 0xff);
                                        m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(*pFloatAsInt & 0xff);
                                        m_nOutputCodeLength += 6;
                                    }
                                    else
                                    {
                                        PrintBinaryAddress();
                                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                                "CONSTF %19.9f\n", fFloatData);
                                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 27;
                                    }
                                    m_nBinaryCodeLength += 6;

                                    m_pchStackTypes[m_nStackCurrentDepth] = VM_STACK_FLOAT;
                                    ++m_nStackCurrentDepth;
                                }
                            }
                        }

                        if (m_pcIdentifierList[nIdentifier].m_pchParameters[nCount2] == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING)
                        {
                            CExoString sStringData = m_pcIdentifierList[nIdentifier].m_psOptionalParameterStringData[nCount2];
                            int nLength = sStringData.GetLength();

                            if (m_nCompileSymbolicOutput == 0)
                            {
                                m_pchOutputCode[m_nOutputCodeLength] = VM_CONST;
                                m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_STRING;
                                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nLength >> 8) & 0xff);
                                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)(nLength & 0xff);
                                for (int nCount3 = 0; nCount3 < nLength; nCount3++)
                                {
                                    m_pchOutputCode[m_nOutputCodeLength + 4 + nCount3] = (sStringData.CStr())[nCount3];
                                }
                                m_nOutputCodeLength += nLength + 4;
                            }
                            else
                            {
                                PrintBinaryAddress();
                                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                        "CONSTS %04x %s\n", nLength, sStringData.CStr());
                                m_nOutputCodeLength += nLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 13;
                            }
                            m_nBinaryCodeLength += nLength + 4;

                            m_pchStackTypes[m_nStackCurrentDepth] = VM_STACK_STRING;
                            ++m_nStackCurrentDepth;
                        }

                        if (m_pcIdentifierList[nIdentifier].m_pchParameters[nCount2] == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT)
                        {
                            int oidObjectData = m_pcIdentifierList[nIdentifier].m_poidOptionalParameterObjectData[nCount2];

                            if (m_nCompileSymbolicOutput == 0)
                            {
                                m_pchOutputCode[m_nOutputCodeLength] = VM_CONST;
                                m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_OBJECT;
                                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((oidObjectData >> 24) & 0xff);
                                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((oidObjectData >> 16) & 0xff);
                                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((oidObjectData >> 8) & 0xff);
                                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(oidObjectData & 0xff);
                                m_nOutputCodeLength += 6;
                            }
                            else
                            {
                                PrintBinaryAddress();
                                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                        "CONSTO %08x\n", oidObjectData);
                                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 16;
                            }
                            m_nBinaryCodeLength += 6;

                            m_pchStackTypes[m_nStackCurrentDepth] = VM_STACK_OBJECT;
                            ++m_nStackCurrentDepth;
                        }
                    }
                }

                return 0;
            }
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_DECLARATION_DOES_NOT_MATCH_PARAMETERS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_WHILE_BLOCK)
    {
        pNode->nIntegerData3 = m_nLoopIdentifier;
        pNode->nIntegerData4 = m_nLoopDepth;
        m_nLoopIdentifier = m_nOutputCodeLength;
        m_nLoopDepth = m_nStackCurrentDepth;
        pNode->nIntegerData = m_nOutputCodeLength;

        if (m_nCompileSymbolicOutput != 0)
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_W1_%08x:\n", m_nOutputCodeLength);
            m_nOutputCodeLength += 14;
        }

        if (m_nGenerateDebuggerOutput != 0)
        {
            StartLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
        }
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SWITCH_BLOCK)
    {
        ++m_nSwitchLevel;
        pNode->nIntegerData2 = m_nSwitchIdentifier;
        pNode->nIntegerData3 = m_nSwitchStackDepth;
        m_nSwitchIdentifier = m_nOutputCodeLength;
        m_nSwitchStackDepth = m_nStackCurrentDepth;

        if (m_nGenerateDebuggerOutput != 0)
        {
            StartLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
        }
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_DOWHILE_BLOCK)
    {
        pNode->nIntegerData3 = m_nLoopIdentifier;
        pNode->nIntegerData4 = m_nLoopDepth;
        m_nLoopIdentifier = m_nOutputCodeLength;
        m_nLoopDepth = m_nStackCurrentDepth;
        pNode->nIntegerData = m_nOutputCodeLength;

        if (m_nCompileSymbolicOutput != 0)
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_DW1_%08x:\n", m_nOutputCodeLength);
            m_nOutputCodeLength += 15;
        }
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_IF_CHOICE)
    {
        pNode->nIntegerData = m_nOutputCodeLength;

        if (m_pchStackTypes[m_nStackCurrentDepth - 1] != VM_STACK_INTEGER)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_INTEGER_NOT_AT_TOP_OF_STACK, pNode);
        }
        --m_nStackCurrentDepth;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JZ;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JZ _I1_%08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 16;
        }
        m_nBinaryCodeLength += 6;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_COND_CHOICE)
    {
        pNode->nIntegerData = m_nOutputCodeLength;

        if (m_pchStackTypes[m_nStackCurrentDepth - 1] != VM_STACK_INTEGER)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_INTEGER_NOT_AT_TOP_OF_STACK, pNode);
        }
        --m_nStackCurrentDepth;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JZ;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JZ _CH1_%08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 17;
        }
        m_nBinaryCodeLength += 6;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_IF_CONDITION)
    {
        if (m_nGenerateDebuggerOutput != 0)
        {
            StartLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
        }
    }
    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_PRE_INCREMENT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_PRE_DECREMENT)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_PRE_INCREMENT)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_INCISP;
            }
            else
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_DECISP;
            }
            m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_INTEGER;
            m_pchOutputCode[m_nOutputCodeLength + 2] = 0;
            m_pchOutputCode[m_nOutputCodeLength + 3] = 0;
            m_pchOutputCode[m_nOutputCodeLength + 4] = 0;
            m_pchOutputCode[m_nOutputCodeLength + 5] = 0;
            pNode->nIntegerData2 = m_nOutputCodeLength;
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_PRE_INCREMENT)
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "INCISP %08x\n", 0);
            }
            else
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "DECISP %08x\n", 0);
            }
            pNode->nIntegerData2 = m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH;
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 16;
        }
        m_nBinaryCodeLength += 6;
    }

    return 0;
}

void CScriptCompiler::StartLineNumberAtBinaryInstruction(int nFile, int nLineNumber, int nBinaryInstruction)
{
    if (m_nCompileSymbolicOutput != 0)
    {
        sprintf(m_pchOutputCode + m_nOutputCodeLength, "Line %05d Starts Here\n", nLineNumber);
        m_nOutputCodeLength += 23;
    }

    if (m_nLineNumber == nLineNumber && m_nLineNumberFile == nFile)
    {
        ++m_nLineNumberDepth;
        return;
    }

    m_nLineNumber = nLineNumber;
    m_nLineNumberFile = nFile;
    m_nLineNumberDepth = 1;
    m_nLineNumberStart = nBinaryInstruction;
}

int CScriptCompiler::AddSymbolToLabelList(int nLocationPointer, int nSymbolType, int nSymbolSubType1, int nSymbolSubType2)
{
    if (m_nSymbolLabelListSize == m_nSymbolLabelList)
    {
        m_nSymbolLabelListSize += CSCRIPTCOMPILER_SYMBOL_LIST_GROW_SIZE;
        CScriptCompilerSymbolTableEntry* pNewSymbolLabelList = new CScriptCompilerSymbolTableEntry[m_nSymbolLabelListSize];

        if (m_pSymbolLabelList != NULL)
        {
            for (int nCount = 0; nCount < m_nSymbolLabelList; ++nCount)
            {
                pNewSymbolLabelList[nCount].m_nType = m_pSymbolLabelList[nCount].m_nType;
                pNewSymbolLabelList[nCount].m_nSubType1 = m_pSymbolLabelList[nCount].m_nSubType1;
                pNewSymbolLabelList[nCount].m_nSubType2 = m_pSymbolLabelList[nCount].m_nSubType2;
                pNewSymbolLabelList[nCount].m_nLocationPointer = m_pSymbolLabelList[nCount].m_nLocationPointer;
                pNewSymbolLabelList[nCount].m_nNextEntry = m_pSymbolLabelList[nCount].m_nNextEntry;
            }
            delete[] m_pSymbolLabelList;
        }
        m_pSymbolLabelList = pNewSymbolLabelList;
    }

    m_pSymbolLabelList[m_nSymbolLabelList].m_nType = nSymbolType;
    m_pSymbolLabelList[m_nSymbolLabelList].m_nSubType1 = nSymbolSubType1;
    m_pSymbolLabelList[m_nSymbolLabelList].m_nSubType2 = nSymbolSubType2;
    m_pSymbolLabelList[m_nSymbolLabelList].m_nLocationPointer = nLocationPointer;
    m_pSymbolLabelList[m_nSymbolLabelList].m_nNextEntry = -1;

    int nChain = nSymbolSubType1 & (CSCRIPTCOMPILER_SYMBOL_LABEL_CHAINS - 1);
    if (m_pnSymbolLabelChain[nChain] == -1)
    {
        m_pnSymbolLabelChain[nChain] = m_nSymbolLabelList;
    }
    else
    {
        int nEntry = m_pnSymbolLabelChain[nChain];
        while (m_pSymbolLabelList[nEntry].m_nNextEntry != -1)
        {
            nEntry = m_pSymbolLabelList[nEntry].m_nNextEntry;
        }
        m_pSymbolLabelList[nEntry].m_nNextEntry = m_nSymbolLabelList;
    }

    ++m_nSymbolLabelList;

    return 0;
}

int CScriptCompiler::InVisitGenerateCode(CScriptParseTreeNode* pNode)
{
    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STRUCTURE_DEFINITION)
    {
        if (m_nStructureDefinition != 1)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }
        m_nStructureDefinition = 2;

        if (pNode->pLeft == NULL || pNode->pLeft->nOperation != CSCRIPTCOMPILER_OPERATION_KEYWORD_STRUCT)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }

        for (int nCount = 0; nCount < m_nMaxStructures; ++nCount)
        {
            if (*pNode->pLeft->m_psStringData == m_pcStructList[nCount].m_psName)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_STRUCTURE_REDEFINED, pNode);
            }
        }

        m_pcStructList[m_nMaxStructures].m_psName = *pNode->pLeft->m_psStringData;
        m_pcStructList[m_nMaxStructures].m_nByteSize = 0;
        m_pcStructList[m_nMaxStructures].m_nFieldStart = m_nMaxStructureFields;
        m_pcStructList[m_nMaxStructures].m_nFieldEnd = -1;

        if (m_nCompileSymbolicOutput != 0)
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "Start Struct t%s\n", m_pcStructList[m_nMaxStructures].m_psName.CStr());
            m_nOutputCodeLength += strlen(m_pcStructList[m_nMaxStructures].m_psName.CStr()) + 15;
        }

        m_nStructureDefinitionFieldStart = m_nMaxStructureFields;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ASSIGNMENT)
    {
        if (pNode->pRight == NULL || pNode->pLeft == NULL ||
            (pNode->pRight->nOperation != CSCRIPTCOMPILER_OPERATION_VARIABLE &&
             pNode->pRight->nOperation != CSCRIPTCOMPILER_OPERATION_STRUCTURE_PART))
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_INVALID_PARAMETERS_FOR_ASSIGNMENT, pNode);
        }
        m_bAssignmentToVariable = TRUE;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT_NO_DEBUG)
    {
        if ((pNode->pLeft != NULL && pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_DECLARATION) ||
            (pNode->pLeft != NULL && pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT_LIST &&
              pNode->pLeft->pLeft != NULL &&
              (pNode->pLeft->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT ||
               pNode->pLeft->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT_NO_DEBUG) &&
              pNode->pLeft->pLeft->pLeft != NULL &&
              pNode->pLeft->pLeft->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_DECLARATION))
        {
            if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT && m_nGenerateDebuggerOutput != 0)
            {
                EndLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
            }
            return 0;
        }

        pNode->nIntegerData = (pNode->m_nStackPointer - m_nStackCurrentDepth) * 4;
        m_nStackCurrentDepth = pNode->m_nStackPointer;

        if (pNode->nIntegerData != 0)
        {
            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_MOVSP;
                m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((pNode->nIntegerData >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((pNode->nIntegerData >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((pNode->nIntegerData >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(pNode->nIntegerData & 0xff);
                m_nOutputCodeLength += 6;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "MOVSP %08x\n", pNode->nIntegerData);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 15;
            }
            m_nBinaryCodeLength += 6;
        }

        if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT && m_nGenerateDebuggerOutput != 0)
        {
            EndLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SWITCH_BLOCK)
    {
        return GenerateCodeForSwitchLabels(pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_WHILE_BLOCK)
    {
        pNode->nIntegerData2 = m_nOutputCodeLength;

        if (m_pchStackTypes[m_nStackCurrentDepth - 1] != VM_STACK_INTEGER)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_INTEGER_NOT_AT_TOP_OF_STACK, pNode);
        }
        --m_nStackCurrentDepth;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JZ;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JZ _W2_%08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 16;
        }
        m_nBinaryCodeLength += 6;

        if (m_nGenerateDebuggerOutput != 0)
        {
            EndLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
        }
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_IF_CHOICE)
    {
        pNode->nIntegerData2 = m_nOutputCodeLength;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JMP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 6;

            int nJmpLength = m_nOutputCodeLength - pNode->nIntegerData;
            m_pchOutputCode[pNode->nIntegerData + 2] = (char)((nJmpLength >> 24) & 0xff);
            m_pchOutputCode[pNode->nIntegerData + 3] = (char)((nJmpLength >> 16) & 0xff);
            m_pchOutputCode[pNode->nIntegerData + 4] = (char)((nJmpLength >> 8) & 0xff);
            m_pchOutputCode[pNode->nIntegerData + 5] = (char)(nJmpLength & 0xff);
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JMP _I2_%08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 17;
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_I1_%08x:\n", pNode->nIntegerData);
            m_nOutputCodeLength += 14;
        }
        m_nBinaryCodeLength += 6;

        if (pNode->pRight != NULL)
        {
            if (m_nGenerateDebuggerOutput != 0)
            {
                StartLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
            }

            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_NOP;
                m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
                m_nOutputCodeLength += 2;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "NOP\n");
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 4;
            }
            m_nBinaryCodeLength += 2;

            if (m_nGenerateDebuggerOutput != 0)
            {
                EndLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
            }
        }
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_COND_CHOICE)
    {
        pNode->nIntegerData2 = m_nOutputCodeLength;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JMP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 6;

            int nJmpLength = m_nOutputCodeLength - pNode->nIntegerData;
            m_pchOutputCode[pNode->nIntegerData + 2] = (char)((nJmpLength >> 24) & 0xff);
            m_pchOutputCode[pNode->nIntegerData + 3] = (char)((nJmpLength >> 16) & 0xff);
            m_pchOutputCode[pNode->nIntegerData + 4] = (char)((nJmpLength >> 8) & 0xff);
            m_pchOutputCode[pNode->nIntegerData + 5] = (char)(nJmpLength & 0xff);
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JMP _CH2_%08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 18;
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_CH1_%08x:\n", pNode->nIntegerData);
            m_nOutputCodeLength += 15;
        }
        m_nBinaryCodeLength += 6;

        int nSize = 4;
        if (pNode->pLeft != NULL && pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
        {
            nSize = GetStructureSize(*pNode->pLeft->m_psTypeName);
        }
        m_nStackCurrentDepth -= nSize >> 2;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_FUNCTION && m_bFunctionImp == TRUE)
    {
        pNode->m_nStackPointer = m_nStackCurrentDepth;
        m_nFunctionImpAbortStackPointer = m_nStackCurrentDepth;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_LOGICAL_AND && pNode->pLeft != NULL)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_CPTOPSP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = CSCRIPTCOMPILER_AUXCODE_TYPE_VOID;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)0xff;
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)0xff;
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)0xff;
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)0xfc;
            m_pchOutputCode[m_nOutputCodeLength + 6] = 0;
            m_pchOutputCode[m_nOutputCodeLength + 7] = 4;
            m_nOutputCodeLength += 8;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "CPTOPSP %08x,%04x\n", -4, 4);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 22;
        }
        m_nBinaryCodeLength += 8;
        AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, FALSE);

        pNode->nIntegerData = m_nOutputCodeLength;

        if (m_pchStackTypes[m_nStackCurrentDepth - 1] != VM_STACK_INTEGER)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_INTEGER_NOT_AT_TOP_OF_STACK, pNode);
        }
        --m_nStackCurrentDepth;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JZ;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JZ _ILA_%08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 17;
        }
        m_nBinaryCodeLength += 6;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_LOGICAL_OR && pNode->pLeft != NULL)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_CPTOPSP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = CSCRIPTCOMPILER_AUXCODE_TYPE_VOID;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)0xff;
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)0xff;
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)0xff;
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)0xfc;
            m_pchOutputCode[m_nOutputCodeLength + 6] = 0;
            m_pchOutputCode[m_nOutputCodeLength + 7] = 4;
            m_nOutputCodeLength += 8;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "CPTOPSP %08x,%04x\n", -4, 4);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 22;
        }
        m_nBinaryCodeLength += 8;
        AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, FALSE);

        if (m_pchStackTypes[m_nStackCurrentDepth - 1] != VM_STACK_INTEGER)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_INTEGER_NOT_AT_TOP_OF_STACK, pNode);
        }
        --m_nStackCurrentDepth;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JZ;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_pchOutputCode[m_nOutputCodeLength + 2] = 0;
            m_pchOutputCode[m_nOutputCodeLength + 3] = 0;
            m_pchOutputCode[m_nOutputCodeLength + 4] = 0;
            m_pchOutputCode[m_nOutputCodeLength + 5] = 20;
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JZ _ILO1_%08x\n", m_nOutputCodeLength + 66);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 18;
        }
        m_nBinaryCodeLength += 6;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_CPTOPSP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = CSCRIPTCOMPILER_AUXCODE_TYPE_VOID;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)0xff;
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)0xff;
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)0xff;
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)0xfc;
            m_pchOutputCode[m_nOutputCodeLength + 6] = 0;
            m_pchOutputCode[m_nOutputCodeLength + 7] = 4;
            m_nOutputCodeLength += 8;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "CPTOPSP %08x,%04x\n", -4, 4);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 22;
        }
        m_nBinaryCodeLength += 8;

        pNode->nIntegerData = m_nOutputCodeLength;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JZ;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JMP _ILO2_%08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 19;
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_ILO1_%08x:\n", pNode->nIntegerData);
            m_nOutputCodeLength += 16;
        }
        m_nBinaryCodeLength += 6;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STRUCTURE_PART)
    {
        m_bInStructurePart = TRUE;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_DOWHILE_BLOCK)
    {
        if (m_nGenerateDebuggerOutput != 0)
        {
            StartLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
        }

        if (m_nCompileSymbolicOutput == 0)
        {
            AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_CONTINUE, m_nLoopIdentifier, 0);
        }
        else
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_CN_%08x:\n", m_nLoopIdentifier);
            m_nOutputCodeLength += 14;
        }
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT)
    {
        if (m_nGenerateDebuggerOutput != 0)
        {
            EndLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
        }
    }

    return 0;
}

int CScriptCompiler::GetStructureSize(const CExoString& sStructureName)
{
    for (int nCount = 0; nCount < m_nMaxStructures; ++nCount)
    {
        if (sStructureName == m_pcStructList[nCount].m_psName)
        {
            return m_pcStructList[nCount].m_nByteSize;
        }
    }

    return 0;
}

int CScriptCompiler::PostVisitGenerateCode(CScriptParseTreeNode* pNode)
{
    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ASSIGNMENT)
    {
        if (pNode->pRight != NULL && pNode->pLeft != NULL)
        {
            if (pNode->pRight->nType == pNode->pLeft->nType)
            {
                if (pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT &&
                    *pNode->pRight->m_psTypeName != *pNode->pLeft->m_psTypeName)
                {
                    return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_MISMATCHED_TYPES, pNode);
                }
                pNode->nType = pNode->pRight->nType;
                if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                {
                    if (pNode->m_psTypeName != NULL)
                    {
                        delete pNode->m_psTypeName;
                    }
                    pNode->m_psTypeName = new CExoString(pNode->pLeft->m_psTypeName->CStr());
                }

                int nStackElementsDown = pNode->pRight->nIntegerData - (m_nStackCurrentDepth * 4);
                int nSize = 4;
                if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                {
                    nSize = GetStructureSize(*pNode->m_psTypeName);
                }

                BOOL bOperateOnStackPointer = TRUE;
                if (pNode->pRight->nIntegerData < m_nGlobalVariableSize && m_bGlobalVariableDefinition == FALSE)
                {
                    bOperateOnStackPointer = FALSE;
                    nStackElementsDown = pNode->pRight->nIntegerData - m_nGlobalVariableSize;
                }

                if (m_nCompileSymbolicOutput == 0)
                {
                    if (bOperateOnStackPointer == TRUE)
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_CPDOWNSP;
                    }
                    else
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_CPDOWNBP;
                    }
                    m_pchOutputCode[m_nOutputCodeLength + 1] = CSCRIPTCOMPILER_AUXCODE_TYPE_VOID;
                    m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackElementsDown >> 24) & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackElementsDown >> 16) & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackElementsDown >> 8) & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackElementsDown & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 6] = (char)((nSize >> 8) & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 7] = (char)(nSize & 0xff);
                    m_nOutputCodeLength += 8;
                }
                else
                {
                    PrintBinaryAddress();
                    if (bOperateOnStackPointer == TRUE)
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                "CPDOWNSP %08x,%04x\n", nStackElementsDown, nSize);
                    }
                    else
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                "CPDOWNBP %08x,%04x\n", nStackElementsDown, nSize);
                    }
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 23;
                }
                m_nBinaryCodeLength += 8;

                m_bAssignmentToVariable = FALSE;
                return 0;
            }
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_MISMATCHED_TYPES, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_VOID)
    {
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_INT)
    {
        m_nVarStackVariableType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_FLOAT)
    {
        m_nVarStackVariableType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_STRING)
    {
        m_nVarStackVariableType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_OBJECT)
    {
        m_nVarStackVariableType = CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT;
        return 0;
    }

    if (pNode->nOperation >= CSCRIPTCOMPILER_OPERATION_KEYWORD_ENGINE_STRUCTURE0 &&
        pNode->nOperation <= CSCRIPTCOMPILER_OPERATION_KEYWORD_ENGINE_STRUCTURE9)
    {
        m_nVarStackVariableType = CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 +
                                  (pNode->nOperation - CSCRIPTCOMPILER_OPERATION_KEYWORD_ENGINE_STRUCTURE0);
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_STRUCT)
    {
        if (m_nStructureDefinition != 1)
        {
            m_nVarStackVariableType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT;
            m_sVarStackVariableTypeName = *pNode->m_psStringData;
        }
        return 0;
    }

    int nCount, nCount2;
    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_VARIABLE)
    {
        if (m_nVarStackVariableType != CSCRIPTCOMPILER_OPERATION_KEYWORD_DECLARATION)
        {
            if (m_nStructureDefinition == 0)
            {
                for (nCount = m_nOccupiedVariables; nCount >= 0; --nCount)
                {
                    if (m_pcVarStackList[nCount].m_psVarName == *pNode->m_psStringData &&
                        m_pcVarStackList[nCount].m_nVarLevel == m_nVarStackRecursionLevel)
                    {
                        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_VARIABLE_ALREADY_USED_WITHIN_SCOPE, pNode);
                    }
                }

                ++m_nOccupiedVariables;
                if (m_bGlobalVariableDefinition != FALSE)
                {
                    ++m_nGlobalVariables;
                    if (m_nVarStackVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                    {
                        m_nGlobalVariableSize += GetStructureSize(m_sVarStackVariableTypeName);
                    }
                    else
                    {
                        m_nGlobalVariableSize += 4;
                    }
                }

                m_pcVarStackList[m_nOccupiedVariables].m_psVarName = *pNode->m_psStringData;
                m_pcVarStackList[m_nOccupiedVariables].m_nVarType = m_nVarStackVariableType;
                if (m_nVarStackVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                {
                    m_pcVarStackList[m_nOccupiedVariables].m_sVarStructureName = m_sVarStackVariableTypeName;

                    int count;
                    BOOL bFoundStructure = FALSE;
                    for (count = 0; count < m_nMaxStructures; ++count)
                    {
                        if (m_sVarStackVariableTypeName == m_pcStructList[count].m_psName)
                        {
                            bFoundStructure = TRUE;
                        }
                    }
                    if (bFoundStructure == FALSE)
                    {
                        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNDEFINED_STRUCTURE, pNode);
                    }
                }
                else
                {
                    m_sVarStackVariableTypeName = "";
                }

                m_pcVarStackList[m_nOccupiedVariables].m_nVarLevel = m_nVarStackRecursionLevel;
                m_pcVarStackList[m_nOccupiedVariables].m_nVarRunTimeLocation = m_nStackCurrentDepth * 4;

                int nOccupiedVariables = m_nOccupiedVariables;
                int nStackCurrentDepth = m_nStackCurrentDepth;
                int nGlobalVariableSize = m_nGlobalVariableSize;
                AddVariableToStack(m_nVarStackVariableType, &m_sVarStackVariableTypeName, TRUE);

                if (m_bGlobalVariableDefinition != FALSE)
                {
                    AddToSymbolTableVarStack(nOccupiedVariables, nStackCurrentDepth, 0);
                }
                else
                {
                    AddToSymbolTableVarStack(nOccupiedVariables, nStackCurrentDepth, nGlobalVariableSize);
                }
            }
            else
            {
                for (nCount = m_nStructureDefinitionFieldStart; nCount < m_nMaxStructureFields; ++nCount)
                {
                    if (m_pcStructFieldList[nCount].m_psVarName == *pNode->m_psStringData)
                    {
                        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_VARIABLE_USED_TWICE_IN_SAME_STRUCTURE, pNode);
                    }
                }

                m_pcStructFieldList[m_nMaxStructureFields].m_pchType = (char)m_nVarStackVariableType;
                if (m_nVarStackVariableType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                {
                    m_pcStructFieldList[m_nMaxStructureFields].m_psStructureName = m_sVarStackVariableTypeName;
                }
                m_pcStructFieldList[m_nMaxStructureFields].m_psVarName = *pNode->m_psStringData;
                m_pcStructFieldList[m_nMaxStructureFields].m_nLocation = 0;

                if (m_nCompileSymbolicOutput != 0)
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength, "Struct Var In! %s at %08x:Loc %05d\n", pNode->m_psStringData->CStr(),
                            m_nBinaryCodeLength, m_nStackCurrentDepth * 4 - m_nGlobalVariableSize);
                    m_nOutputCodeLength += strlen(pNode->m_psStringData->CStr()) + 38;

                    if (m_pcStructFieldList[m_nMaxStructureFields].m_pchType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength, "Struct Var Type: t%s\n", m_sVarStackVariableTypeName.CStr());
                        m_nOutputCodeLength += strlen(m_sVarStackVariableTypeName.CStr()) + 19;
                    }
                    else if (m_pcStructFieldList[m_nMaxStructureFields].m_pchType >= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 &&
                             m_pcStructFieldList[m_nMaxStructureFields].m_pchType <= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9)
                    {
                        char chType = (char)(m_pcStructFieldList[m_nMaxStructureFields].m_pchType - CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 + '0');
                        sprintf(m_pchOutputCode + m_nOutputCodeLength, "Struct Var Type: e%c\n", chType);
                        m_nOutputCodeLength += 20;
                    }
                    else
                    {
                        char chType = 'i';
                        if (m_pcStructFieldList[m_nMaxStructureFields].m_pchType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
                        {
                            chType = 'f';
                        }
                        else if (m_pcStructFieldList[m_nMaxStructureFields].m_pchType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT)
                        {
                            chType = 'o';
                        }
                        else if (m_pcStructFieldList[m_nMaxStructureFields].m_pchType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING)
                        {
                            chType = 's';
                        }
                        sprintf(m_pchOutputCode + m_nOutputCodeLength, "Var Type: %c\n", chType);
                        m_nOutputCodeLength += 12;
                    }
                }
                ++m_nMaxStructureFields;
            }
        }
        else
        {
            if (m_bInStructurePart == TRUE)
            {
                return 0;
            }

            for (nCount = m_nOccupiedVariables; nCount >= 0; --nCount)
            {
                if (m_pcVarStackList[nCount].m_psVarName == *pNode->m_psStringData)
                {
                    delete pNode->m_psStringData;
                    pNode->m_psStringData = NULL;

                    pNode->nType = m_pcVarStackList[nCount].m_nVarType;
                    if (pNode->m_psTypeName != NULL)
                    {
                        delete pNode->m_psTypeName;
                    }
                    if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                    {
                        pNode->m_psTypeName = new CExoString(m_pcVarStackList[nCount].m_sVarStructureName.CStr());
                    }
                    else
                    {
                        pNode->m_psTypeName = NULL;
                    }

                    pNode->nIntegerData = m_pcVarStackList[nCount].m_nVarRunTimeLocation;

                    if (m_bAssignmentToVariable == FALSE)
                    {
                        int nStackElementsDown = pNode->nIntegerData - (m_nStackCurrentDepth * 4);
                        int nSize = 4;
                        if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                        {
                            nSize = GetStructureSize(*pNode->m_psTypeName);
                        }

                        BOOL bOperateOnStackPointer = TRUE;
                        if (pNode->nIntegerData < m_nGlobalVariableSize && m_bGlobalVariableDefinition == FALSE)
                        {
                            bOperateOnStackPointer = FALSE;
                            nStackElementsDown = pNode->nIntegerData - m_nGlobalVariableSize;
                        }

                        if (m_nCompileSymbolicOutput == 0)
                        {
                            if (bOperateOnStackPointer == TRUE)
                            {
                                m_pchOutputCode[m_nOutputCodeLength] = VM_CPTOPSP;
                            }
                            else
                            {
                                m_pchOutputCode[m_nOutputCodeLength] = VM_CPTOPBP;
                            }
                            m_pchOutputCode[m_nOutputCodeLength + 1] = CSCRIPTCOMPILER_AUXCODE_TYPE_VOID;
                            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackElementsDown >> 24) & 0xff);
                            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackElementsDown >> 16) & 0xff);
                            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackElementsDown >> 8) & 0xff);
                            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackElementsDown & 0xff);
                            m_pchOutputCode[m_nOutputCodeLength + 6] = (char)((nSize >> 8) & 0xff);
                            m_pchOutputCode[m_nOutputCodeLength + 7] = (char)(nSize & 0xff);
                            m_nOutputCodeLength += 8;
                        }
                        else
                        {
                            PrintBinaryAddress();
                            if (bOperateOnStackPointer == TRUE)
                            {
                                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                        "CPTOPSP %08x,%04x\n", nStackElementsDown, nSize);
                            }
                            else
                            {
                                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                        "CPTOPBP %08x,%04x\n", nStackElementsDown, nSize);
                            }
                            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 22;
                        }
                        m_nBinaryCodeLength += 8;

                        AddVariableToStack(pNode->nType, pNode->m_psTypeName, FALSE);
                    }

                    return 0;
                }
            }

            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_VARIABLE_DEFINED_WITHOUT_TYPE, pNode);
        }

        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_INTEGER)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_CONST;
            m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_INTEGER;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((pNode->nIntegerData >> 24) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((pNode->nIntegerData >> 16) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((pNode->nIntegerData >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(pNode->nIntegerData & 0xff);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "CONSTI %08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 16;
        }
        m_nBinaryCodeLength += 6;

        pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
        m_pchStackTypes[m_nStackCurrentDepth] = VM_STACK_INTEGER;
        ++m_nStackCurrentDepth;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_OBJECT)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_CONST;
            m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_OBJECT;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((pNode->nIntegerData >> 24) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((pNode->nIntegerData >> 16) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((pNode->nIntegerData >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(pNode->nIntegerData & 0xff);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "CONSTO %08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 16;
        }
        m_nBinaryCodeLength += 6;

        pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT;
        m_pchStackTypes[m_nStackCurrentDepth] = VM_STACK_OBJECT;
        ++m_nStackCurrentDepth;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_FLOAT)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_CONST;
            m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_FLOAT;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((*((int*)&pNode->fFloatData) >> 24) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((*((int*)&pNode->fFloatData) >> 16) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((*((int*)&pNode->fFloatData) >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(*((int*)&pNode->fFloatData) & 0xff);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "CONSTF %19.9f\n", pNode->fFloatData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 27;
        }
        m_nBinaryCodeLength += 6;

        pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;
        m_pchStackTypes[m_nStackCurrentDepth] = VM_STACK_FLOAT;
        ++m_nStackCurrentDepth;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_VECTOR)
    {
        for (int nCount = 0; nCount < 3; ++nCount)
        {
            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_CONST;
                m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_FLOAT;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((*((int*)&pNode->fVectorData[nCount]) >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((*((int*)&pNode->fVectorData[nCount]) >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((*((int*)&pNode->fVectorData[nCount]) >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(*((int*)&pNode->fVectorData[nCount]) & 0xff);
                m_nOutputCodeLength += 6;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                        "CONSTF %19.9f\n", pNode->fFloatData);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 27;
            }
            m_nBinaryCodeLength += 6;

            m_pchStackTypes[m_nStackCurrentDepth] = VM_STACK_FLOAT;
            ++m_nStackCurrentDepth;
        }

        pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT;
        pNode->m_psTypeName = new CExoString("vector");
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONSTANT_STRING)
    {
        int nLength = pNode->m_psStringData->GetLength();

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_CONST;
            m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_STRING;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nLength >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)(nLength & 0xff);
            for (nCount = 0; nCount < nLength; nCount++)
            {
                m_pchOutputCode[m_nOutputCodeLength + 4 + nCount] = pNode->m_psStringData->CStr()[nCount];
            }
            m_nOutputCodeLength += nLength + 4;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "CONSTS %04x %s\n", nLength, pNode->m_psStringData->CStr());
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + nLength + 13;
        }
        m_nBinaryCodeLength += nLength + 4;

        pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING;
        m_pchStackTypes[m_nStackCurrentDepth] = VM_STACK_STRING;
        ++m_nStackCurrentDepth;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_DECLARATION)
    {
        m_nVarStackVariableType = CSCRIPTCOMPILER_OPERATION_KEYWORD_DECLARATION;
        pNode->nType = 0;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_VARIABLE_LIST ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT_LIST)
    {
        pNode->nType = 0;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ACTION_ARG_LIST)
    {
        if (pNode->pRight != NULL)
        {
            pNode->nType = pNode->pRight->nType;
            if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                if (pNode->m_psTypeName != NULL)
                {
                    delete pNode->m_psTypeName;
                }
                pNode->m_psTypeName = new CExoString(pNode->pRight->m_psTypeName->CStr());
            }
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ACTION_PARAMETER)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_RETN;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 2;

            int nJmpLength = m_nOutputCodeLength - pNode->nIntegerData;
            m_pchOutputCode[pNode->nIntegerData + 2] = (char)((nJmpLength >> 24) & 0xff);
            m_pchOutputCode[pNode->nIntegerData + 3] = (char)((nJmpLength >> 16) & 0xff);
            m_pchOutputCode[pNode->nIntegerData + 4] = (char)((nJmpLength >> 8) & 0xff);
            m_pchOutputCode[pNode->nIntegerData + 5] = (char)(nJmpLength & 0xff);
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RETN\n");
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 5;
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_X%08x:\n", pNode->nIntegerData);
            m_nOutputCodeLength += 12;
        }
        m_nBinaryCodeLength += 2;

        if (pNode->pLeft != NULL)
        {
            pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_ACTION;
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ACTION_ID)
    {
        pNode->nIntegerData = GetIdentifierByName(*pNode->m_psStringData);
        if (pNode->nIntegerData < 0)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ACTION)
    {
        if (pNode->pRight != NULL)
        {

        //
        CScriptParseTreeNode* pTracePtr;
        int nParameters = 0;
        pTracePtr = pNode->pLeft;

        while (pTracePtr != NULL)
        {
            if (pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ACTION &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE1 &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE2 &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE3 &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE4 &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE5 &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE6 &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE7 &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE8 &&
                pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
            }

            m_pchActionParameters[nParameters] = (char)pTracePtr->nType;
            if (pTracePtr->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                CExoString sStructureName = *pTracePtr->m_psTypeName;
                m_pchActionParameterStructureNames[nParameters] = sStructureName;
                int nSize = GetStructureSize(sStructureName) >> 2;
                m_nStackCurrentDepth -= nSize;
            }
            else if (pTracePtr->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ACTION)
            {
                --m_nStackCurrentDepth;
            }

            ++nParameters;
            pTracePtr = pTracePtr->pLeft;
        }

        int nIdentifier = pNode->pRight->nIntegerData;
        BOOL bMatch = TRUE;

        if (nParameters > m_pcIdentifierList[nIdentifier].m_nParameters)
        {
            bMatch = FALSE;
        }
        if (nParameters < m_pcIdentifierList[nIdentifier].m_nNonOptionalParameters)
        {
            bMatch = FALSE;
        }

        for (nCount2 = 0; nCount2 < nParameters; ++nCount2)
        {
            if (m_pchActionParameters[nCount2] != m_pcIdentifierList[nIdentifier].m_pchParameters[nCount2] ||
                (m_pchActionParameters[nCount2] == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT &&
                 m_pchActionParameterStructureNames[nCount2] != m_pcIdentifierList[nIdentifier].m_psStructureParameterNames[nCount2]))
            {
                bMatch = FALSE;
            }
        }

        if (bMatch == TRUE)
        {

        if (nParameters < m_pcIdentifierList[nIdentifier].m_nParameters)
        {
            for (int cnt = nParameters; cnt < m_pcIdentifierList[nIdentifier].m_nParameters; ++cnt)
            {
                if (m_pcIdentifierList[nIdentifier].m_pchParameters[cnt] == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                {
                    m_pchActionParameterStructureNames[nParameters] = m_pcIdentifierList[nIdentifier].m_psStructureParameterNames[cnt];
                    int nSize = GetStructureSize(m_pcIdentifierList[nIdentifier].m_psStructureParameterNames[cnt]) >> 2;
                    m_nStackCurrentDepth -= nSize;
                }
                else if (m_pcIdentifierList[nIdentifier].m_pchParameters[cnt] != CSCRIPTCOMPILER_TOKEN_KEYWORD_ACTION)
                {
                    --m_nStackCurrentDepth;
                }
            }
        }

        if (m_pcIdentifierList[nIdentifier].m_nReturnType != CSCRIPTCOMPILER_TOKEN_VOID_IDENTIFIER)
        {
            if (pNode->m_psTypeName != NULL)
            {
                delete pNode->m_psTypeName;
            }
            pNode->m_psTypeName = NULL;

            if (m_pcIdentifierList[nIdentifier].m_nReturnType == CSCRIPTCOMPILER_TOKEN_INTEGER_IDENTIFIER)
            {
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
            }
            else if (m_pcIdentifierList[nIdentifier].m_nReturnType == CSCRIPTCOMPILER_TOKEN_FLOAT_IDENTIFIER)
            {
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;
            }
            else if (m_pcIdentifierList[nIdentifier].m_nReturnType == CSCRIPTCOMPILER_TOKEN_OBJECT_IDENTIFIER)
            {
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT;
            }
            else if (m_pcIdentifierList[nIdentifier].m_nReturnType == CSCRIPTCOMPILER_TOKEN_STRING_IDENTIFIER)
            {
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING;
            }
            else if (m_pcIdentifierList[nIdentifier].m_nReturnType >= CSCRIPTCOMPILER_TOKEN_ENGINE_STRUCTURE0_IDENTIFIER &&
                     m_pcIdentifierList[nIdentifier].m_nReturnType <= CSCRIPTCOMPILER_TOKEN_ENGINE_STRUCTURE9_IDENTIFIER)
            {
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 +
                               (m_pcIdentifierList[nIdentifier].m_nReturnType - CSCRIPTCOMPILER_TOKEN_ENGINE_STRUCTURE0_IDENTIFIER);
            }
            else if (m_pcIdentifierList[nIdentifier].m_nReturnType == CSCRIPTCOMPILER_TOKEN_STRUCTURE_IDENTIFIER)
            {
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT;
                pNode->m_psTypeName = new CExoString(m_pcIdentifierList[nIdentifier].m_psStructureReturnName.CStr());
            }

            if (pNode->nIntegerData == 0)
            {
                AddVariableToStack(pNode->nType, pNode->m_psTypeName, FALSE);
            }
        }

        if (pNode->nIntegerData == 0)
        {
            int nIdentifierOrder = m_pcIdentifierList[nIdentifier].m_nIdIdentifier;

            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_ACTION;
                m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nIdentifierOrder >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)(nIdentifierOrder & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)(m_pcIdentifierList[nIdentifier].m_nParameters & 0xff);
                m_nOutputCodeLength += 5;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                        "ACTION %04x %02x\n", nIdentifierOrder & 0xffff,
                        m_pcIdentifierList[nIdentifier].m_nParameters & 0xffff);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 15;
            }
            m_nBinaryCodeLength += 5;
        }
        else
        {
            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_JSR;
                m_pchOutputCode[m_nOutputCodeLength + 1] = 0;

                AddSymbolToQueryList(m_nOutputCodeLength + 2, CSCRIPTCOMPILER_SYMBOL_FUNCTION_ENTRY, nIdentifier, 0);
                m_nOutputCodeLength += 6;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                        "JSR FE_%s\n", m_pcIdentifierList[nIdentifier].m_psIdentifier.CStr());
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH +
                                       m_pcIdentifierList[nIdentifier].m_psIdentifier.GetLength() + 8;
            }
            m_nBinaryCodeLength += 6;
        }

        return 0;
        } return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_DECLARATION_DOES_NOT_MATCH_PARAMETERS, pNode); }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode); }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT_NO_DEBUG)
    {
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_FOR_BLOCK)
    {
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_COMPOUND_STATEMENT)
    {
        int nStackAtStart = m_nStackCurrentDepth;

        while (m_nOccupiedVariables >= 0 &&
               m_pcVarStackList[m_nOccupiedVariables].m_nVarLevel == m_nVarStackRecursionLevel)
        {
            if (m_pcVarStackList[m_nOccupiedVariables].m_nVarType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                int nSize = GetStructureSize(m_pcVarStackList[m_nOccupiedVariables].m_sVarStructureName) >> 2;
                m_nStackCurrentDepth -= nSize;
            }
            else
            {
                --m_nStackCurrentDepth;
            }
            RemoveFromSymbolTableVarStack(m_nOccupiedVariables, m_nStackCurrentDepth, m_nGlobalVariableSize);
            --m_nOccupiedVariables;
        }

        --m_nVarStackRecursionLevel;

        int nStackModifier = (m_nStackCurrentDepth - nStackAtStart) * 4;
        if (nStackModifier != 0)
        {
            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_MOVSP;
                m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackModifier >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackModifier >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackModifier >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackModifier & 0xff);
                m_nOutputCodeLength += 6;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "MOVSP %08x\n", nStackModifier);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 15;
            }
            m_nBinaryCodeLength += 6;
        }

        if (pNode->m_nStackPointer != m_nStackCurrentDepth)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_INCORRECT_VARIABLE_STATE_LEFT_ON_STACK, pNode);
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_IF_CONDITION ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_COND_CONDITION ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_WHILE_CONDITION ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_DOWHILE_CONDITION ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SWITCH_CONDITION)
    {
        if (pNode->pLeft != NULL)
        {
            pNode->nType = pNode->pLeft->nType;
            if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                if (pNode->m_psTypeName != NULL)
                {
                    delete pNode->m_psTypeName;
                }
                pNode->m_psTypeName = new CExoString(pNode->pLeft->m_psTypeName->CStr());
            }
        }

        if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SWITCH_CONDITION)
        {
            if (m_pchStackTypes[m_nStackCurrentDepth - 1] != VM_STACK_INTEGER)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_SWITCH_MUST_EVALUATE_TO_AN_INTEGER, pNode);
            }

            ++m_nOccupiedVariables;
            m_pcVarStackList[m_nOccupiedVariables].m_psVarName = "#switcheval";
            m_pcVarStackList[m_nOccupiedVariables].m_nVarType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
            m_pcVarStackList[m_nOccupiedVariables].m_nVarLevel = m_nVarStackRecursionLevel;
            m_pcVarStackList[m_nOccupiedVariables].m_nVarRunTimeLocation = (m_nStackCurrentDepth - 1) * 4;
            AddToSymbolTableVarStack(m_nOccupiedVariables, m_nStackCurrentDepth - 1, m_nGlobalVariableSize);
        }

        if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_IF_CONDITION)
        {
            if (m_nGenerateDebuggerOutput != 0)
            {
                EndLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
            }
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SWITCH_BLOCK)
    {
        RemoveFromSymbolTableVarStack(m_nOccupiedVariables, m_nStackCurrentDepth - 1, m_nGlobalVariableSize);
        --m_nOccupiedVariables;

        if (m_nCompileSymbolicOutput == 0)
        {
            AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_BREAK, m_nSwitchIdentifier, 0);
        }
        else
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_BR_%08x:\n", m_nSwitchIdentifier);
            m_nOutputCodeLength += 14;
        }

        --m_nSwitchLevel;
        m_nSwitchIdentifier = pNode->nIntegerData2;
        m_nSwitchStackDepth = pNode->nIntegerData3;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_WHILE_BLOCK)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JMP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;

            int nJmpLength = pNode->nIntegerData - m_nOutputCodeLength;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nJmpLength >> 24) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nJmpLength >> 16) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nJmpLength >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nJmpLength & 0xff);
            m_nOutputCodeLength += 6;

            nJmpLength = m_nOutputCodeLength - pNode->nIntegerData2;
            m_pchOutputCode[pNode->nIntegerData2 + 2] = (char)((nJmpLength >> 24) & 0xff);
            m_pchOutputCode[pNode->nIntegerData2 + 3] = (char)((nJmpLength >> 16) & 0xff);
            m_pchOutputCode[pNode->nIntegerData2 + 4] = (char)((nJmpLength >> 8) & 0xff);
            m_pchOutputCode[pNode->nIntegerData2 + 5] = (char)(nJmpLength & 0xff);

            AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_BREAK, m_nLoopIdentifier, 0);
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JMP _W1_%08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 17;
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_W2_%08x:\n", pNode->nIntegerData);
            m_nOutputCodeLength += 14;
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_BR_%08x:\n", m_nLoopIdentifier);
            m_nOutputCodeLength += 14;
        }
        m_nBinaryCodeLength += 6;

        pNode->nType = pNode->pLeft->nType;
        if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
        {
            if (pNode->m_psTypeName != NULL)
            {
                delete pNode->m_psTypeName;
            }
            pNode->m_psTypeName = new CExoString(pNode->pLeft->m_psTypeName->CStr());
        }

        m_nLoopIdentifier = pNode->nIntegerData3;
        m_nLoopDepth = pNode->nIntegerData4;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_WHILE_CHOICE)
    {
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_DOWHILE_BLOCK)
    {
        if (m_pchStackTypes[m_nStackCurrentDepth - 1] != VM_STACK_INTEGER)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_INTEGER_NOT_AT_TOP_OF_STACK, pNode);
        }
        --m_nStackCurrentDepth;

        if (m_nCompileSymbolicOutput == 0)
        {
            int nJmpLength = 12;
            m_pchOutputCode[m_nOutputCodeLength] = VM_JZ;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nJmpLength >> 24) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nJmpLength >> 16) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nJmpLength >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nJmpLength & 0xff);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JZ _DW2_%08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 17;
        }
        m_nBinaryCodeLength += 6;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JMP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;

            int nJmpLength = pNode->nIntegerData - m_nOutputCodeLength;
            m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nJmpLength >> 24) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nJmpLength >> 16) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nJmpLength >> 8) & 0xff);
            m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nJmpLength & 0xff);
            m_nOutputCodeLength += 6;

            AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_BREAK, m_nLoopIdentifier, 0);
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JMP _DW1_%08x\n", pNode->nIntegerData);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 18;
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_DW2_%08x:\n", pNode->nIntegerData);
            m_nOutputCodeLength += 15;
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_BR_%08x:\n", m_nLoopIdentifier);
            m_nOutputCodeLength += 14;
        }
        m_nBinaryCodeLength += 6;

        if (m_nGenerateDebuggerOutput != 0)
        {
            EndLineNumberAtBinaryInstruction(pNode->m_nFile, pNode->nLine, m_nBinaryCodeLength);
        }

        pNode->nType = pNode->pRight->nType;
        if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
        {
            if (pNode->m_psTypeName != NULL)
            {
                delete pNode->m_psTypeName;
            }
            pNode->m_psTypeName = new CExoString(pNode->pRight->m_psTypeName->CStr());
        }

        m_nLoopIdentifier = pNode->nIntegerData3;
        m_nLoopDepth = pNode->nIntegerData4;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_IF_CHOICE)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            int nJmpLength = m_nOutputCodeLength - pNode->nIntegerData2;
            m_pchOutputCode[pNode->nIntegerData2 + 2] = (char)((nJmpLength >> 24) & 0xff);
            m_pchOutputCode[pNode->nIntegerData2 + 3] = (char)((nJmpLength >> 16) & 0xff);
            m_pchOutputCode[pNode->nIntegerData2 + 4] = (char)((nJmpLength >> 8) & 0xff);
            m_pchOutputCode[pNode->nIntegerData2 + 5] = (char)(nJmpLength & 0xff);
        }
        else
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_I2_%08x:\n", pNode->nIntegerData);
            m_nOutputCodeLength += 14;
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_IF_BLOCK)
    {
        pNode->nType = pNode->pLeft->nType;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_COND_CHOICE)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            int nJmpLength = m_nOutputCodeLength - pNode->nIntegerData2;
            m_pchOutputCode[pNode->nIntegerData2 + 2] = (char)((nJmpLength >> 24) & 0xff);
            m_pchOutputCode[pNode->nIntegerData2 + 3] = (char)((nJmpLength >> 16) & 0xff);
            m_pchOutputCode[pNode->nIntegerData2 + 4] = (char)((nJmpLength >> 8) & 0xff);
            m_pchOutputCode[pNode->nIntegerData2 + 5] = (char)(nJmpLength & 0xff);
        }
        else
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_CH2_%08x:\n", pNode->nIntegerData);
            m_nOutputCodeLength += 15;
        }

        if (pNode->pLeft->nType != pNode->pRight->nType ||
            (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT &&
             *pNode->pLeft->m_psTypeName != *pNode->pRight->m_psTypeName))
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_CONDITIONAL_MUST_HAVE_MATCHING_RETURN_TYPES, pNode);
        }

        pNode->nType = pNode->pLeft->nType;
        if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
        {
            if (pNode->m_psTypeName != NULL)
            {
                delete pNode->m_psTypeName;
            }
            pNode->m_psTypeName = new CExoString(pNode->pLeft->m_psTypeName->CStr());
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_COND_BLOCK)
    {
        pNode->nType = pNode->pRight->nType;
        if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
        {
            if (pNode->m_psTypeName != NULL)
            {
                delete pNode->m_psTypeName;
            }
            pNode->m_psTypeName = new CExoString(pNode->pRight->m_psTypeName->CStr());
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_NON_VOID_EXPRESSION ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_INTEGER_EXPRESSION)
    {
        int nExpectedTokens = 1;
        if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_ACTION)
        {
            nExpectedTokens = 0;
        }
        if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
        {
            nExpectedTokens = GetStructureSize(*pNode->pLeft->m_psTypeName) >> 2;
        }

        int nRemovedTokens = m_nStackCurrentDepth - pNode->m_nStackPointer;
        if (nRemovedTokens == 0 && nExpectedTokens != 0)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_VOID_EXPRESSION_WHERE_NON_VOID_REQUIRED, pNode);
        }

        if (nRemovedTokens != nExpectedTokens)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_INCORRECT_VARIABLE_STATE_LEFT_ON_STACK, pNode);
        }

        if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_INTEGER_EXPRESSION &&
            m_pchStackTypes[m_nStackCurrentDepth - 1] != VM_STACK_INTEGER)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_NON_INTEGER_EXPRESSION_WHERE_INTEGER_REQUIRED, pNode);
        }

        pNode->nType = pNode->pLeft->nType;
        if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
        {
            if (pNode->m_psTypeName != NULL)
            {
                delete pNode->m_psTypeName;
            }
            pNode->m_psTypeName = new CExoString(pNode->pLeft->m_psTypeName->CStr());
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_LOGICAL_AND)
    {
        if (pNode->pLeft != NULL && pNode->pRight != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_LOGAND;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "LOGANDII\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 9;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;

                if (m_nCompileSymbolicOutput == 0)
                {
                    int nJmpLength = m_nOutputCodeLength - pNode->nIntegerData;
                    m_pchOutputCode[pNode->nIntegerData + 2] = (char)((nJmpLength >> 24) & 0xff);
                    m_pchOutputCode[pNode->nIntegerData + 3] = (char)((nJmpLength >> 16) & 0xff);
                    m_pchOutputCode[pNode->nIntegerData + 4] = (char)((nJmpLength >> 8) & 0xff);
                    m_pchOutputCode[pNode->nIntegerData + 5] = (char)(nJmpLength & 0xff);
                }
                else
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength, "_ILA_%08x:\n", pNode->nIntegerData);
                    m_nOutputCodeLength += 15;
                }
                return 0;
            }
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_LOGICAL_OPERATION_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_LOGICAL_OR)
    {
        if (pNode->pLeft != NULL && pNode->pRight != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;

                if (m_nCompileSymbolicOutput == 0)
                {
                    int nJmpLength = m_nOutputCodeLength - pNode->nIntegerData;
                    m_pchOutputCode[pNode->nIntegerData + 2] = (char)((nJmpLength >> 24) & 0xff);
                    m_pchOutputCode[pNode->nIntegerData + 3] = (char)((nJmpLength >> 16) & 0xff);
                    m_pchOutputCode[pNode->nIntegerData + 4] = (char)((nJmpLength >> 8) & 0xff);
                    m_pchOutputCode[pNode->nIntegerData + 5] = (char)(nJmpLength & 0xff);
                }
                else
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength, "_ILO2_%08x:\n", pNode->nIntegerData);
                    m_nOutputCodeLength += 16;
                }

                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_LOGOR;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "LOGORII\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 8;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_LOGICAL_OPERATION_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_INCLUSIVE_OR)
    {
        if (pNode->pLeft != NULL && pNode->pRight != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_INCOR;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "INCORII\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 8;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_LOGICAL_OPERATION_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_EXCLUSIVE_OR)
    {
        if (pNode->pLeft != NULL && pNode->pRight != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_EXCOR;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "EXCORII\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 8;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_LOGICAL_OPERATION_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_BOOLEAN_AND)
    {
        if (pNode->pLeft != NULL && pNode->pRight != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_BOOLAND;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "BOOLANDII\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 10;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_LOGICAL_OPERATION_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_NOT_EQUAL)
    {
        if (pNode->pLeft != NULL && pNode->pRight != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_EQUAL;
                    }
                    else
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_NEQUAL;
                    }
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "EQUALII\n");
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 8;
                    }
                    else
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "NEQUALII\n");
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 9;
                    }
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_EQUAL;
                    }
                    else
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_NEQUAL;
                    }
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_FLOAT_FLOAT;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "EQUALFF\n");
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 8;
                    }
                    else
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "NEQUALFF\n");
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 9;
                    }
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                --m_nStackCurrentDepth;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_EQUAL;
                    }
                    else
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_NEQUAL;
                    }
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_OBJECT_OBJECT;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "EQUALOO\n");
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 8;
                    }
                    else
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "NEQUALOO\n");
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 9;
                    }
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                --m_nStackCurrentDepth;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_EQUAL;
                    }
                    else
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_NEQUAL;
                    }
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_STRING_STRING;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "EQUALSS\n");
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 8;
                    }
                    else
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "NEQUALSS\n");
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 9;
                    }
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                --m_nStackCurrentDepth;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }

            if (pNode->pLeft->nType >= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 &&
                pNode->pLeft->nType <= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9 &&
                pNode->pRight->nType == pNode->pLeft->nType)
            {
                int nEngineStructure = pNode->pLeft->nType - CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0;

                if (m_nCompileSymbolicOutput == 0)
                {
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_EQUAL;
                    }
                    else
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_NEQUAL;
                    }
                    m_pchOutputCode[m_nOutputCodeLength + 1] = (char)(VM_OPERAND_ENGINE_STRUCTURE_FIRST + nEngineStructure);
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                "EQUALP%1dP%1d\n", nEngineStructure, nEngineStructure);
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 10;
                    }
                    else
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                "NEQUALP%1dP%1d\n", nEngineStructure, nEngineStructure);
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 11;
                    }
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                --m_nStackCurrentDepth;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT &&
                *pNode->pLeft->m_psTypeName == *pNode->pRight->m_psTypeName)
            {
                int nSize = GetStructureSize(*pNode->pLeft->m_psTypeName);

                if (m_nCompileSymbolicOutput == 0)
                {
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_EQUAL;
                    }
                    else
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_NEQUAL;
                    }
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_STRUCTURE_STRUCTURE;
                    m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nSize >> 8) & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 3] = (char)(nSize & 0xff);
                    m_nOutputCodeLength += 4;
                }
                else
                {
                    PrintBinaryAddress();
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_EQUAL)
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                "EQUALTT %04x\n", nSize);
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 13;
                    }
                    else
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                "NEQUALTT %04x\n", nSize);
                        m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 14;
                    }
                }
                m_nBinaryCodeLength += 4;

                m_nStackCurrentDepth -= nSize >> 1;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }

            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_EQUALITY_TEST_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_GEQ ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_GT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_LT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_LEQ)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_GEQ)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_GEQ;
            }
            else if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_GT)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_GT;
            }
            else if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_LT)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_LT;
            }
            else
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_LEQ;
            }
        }
        else
        {
            PrintBinaryAddress();
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH;
            if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_GEQ)
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength, "GEQ");
                m_nOutputCodeLength += 3;
            }
            else if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_GT)
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength, "GT");
                m_nOutputCodeLength += 2;
            }
            else if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_LT)
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength, "LT");
                m_nOutputCodeLength += 2;
            }
            else
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength, "LEQ");
                m_nOutputCodeLength += 3;
            }
        }

        if (pNode->pLeft != NULL && pNode->pRight != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength, "II\n");
                    m_nOutputCodeLength += 3;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_FLOAT_FLOAT;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength, "FF\n");
                    m_nOutputCodeLength += 3;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                --m_nStackCurrentDepth;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }

            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_COMPARISON_TEST_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SHIFT_LEFT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SHIFT_RIGHT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_UNSIGNED_SHIFT_RIGHT)
    {
        if (pNode->pLeft != NULL && pNode->pRight != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SHIFT_LEFT)
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_SHLEFT;
                    }
                    else if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SHIFT_RIGHT)
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_SHRIGHT;
                    }
                    else
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_USHRIGHT;
                    }
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH;

                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SHIFT_LEFT)
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength, "SHLEFT\n");
                        m_nOutputCodeLength += 7;
                    }
                    else if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONDITION_GT)
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength, "SHRIGHT\n");
                        m_nOutputCodeLength += 8;
                    }
                    else
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength, "USHRIGHTII\n");
                        m_nOutputCodeLength += 11;
                    }
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                --m_nStackCurrentDepth;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_SHIFT_OPERATION_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ADD ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SUBTRACT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_MULTIPLY ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_DIVIDE)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ADD)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_ADD;
            }
            else if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SUBTRACT)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_SUB;
            }
            else if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_MULTIPLY)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_MUL;
            }
            else
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_DIV;
            }
        }
        else
        {
            PrintBinaryAddress();
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH;
            if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ADD)
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength, "ADD");
                m_nOutputCodeLength += 3;
            }
            else if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SUBTRACT)
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength, "SUB");
                m_nOutputCodeLength += 3;
            }
            else if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_MULTIPLY)
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength, "MUL");
                m_nOutputCodeLength += 3;
            }
            else
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength, "DIV");
                m_nOutputCodeLength += 3;
            }
        }

        if (pNode->pLeft != NULL && pNode->pRight != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength, "II\n");
                    m_nOutputCodeLength += 3;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                --m_nStackCurrentDepth;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_FLOAT_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength, "FI\n");
                    m_nOutputCodeLength += 3;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                --m_nStackCurrentDepth;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;
                return 0;
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_FLOAT;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength, "IF\n");
                    m_nOutputCodeLength += 3;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                --m_nStackCurrentDepth;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;
                return 0;
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_FLOAT_FLOAT;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength, "FF\n");
                    m_nOutputCodeLength += 3;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                --m_nStackCurrentDepth;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;
                return 0;
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING)
            {
                if (pNode->nOperation != CSCRIPTCOMPILER_OPERATION_ADD)
                {
                    return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_ARITHMETIC_OPERATION_HAS_INVALID_OPERANDS, pNode);
                }

                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_STRING_STRING;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength, "SS\n");
                    m_nOutputCodeLength += 3;
                }
                m_nBinaryCodeLength += 2;

                m_nStackCurrentDepth -= 2;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING;
                return 0;
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                if (*pNode->pLeft->m_psTypeName == "vector" &&
                    *pNode->pRight->m_psTypeName == *pNode->pLeft->m_psTypeName)
                {
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_MULTIPLY ||
                        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_DIVIDE)
                    {
                        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_ARITHMETIC_OPERATION_HAS_INVALID_OPERANDS, pNode);
                    }

                    if (m_nCompileSymbolicOutput == 0)
                    {
                        m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_VECTOR_VECTOR;
                        m_nOutputCodeLength += 2;
                    }
                    else
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength, "VV\n");
                        m_nOutputCodeLength += 3;
                    }
                    m_nBinaryCodeLength += 2;

                    m_nStackCurrentDepth -= 6;
                    AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT, pNode->pLeft->m_psTypeName, FALSE);
                    pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT;
                    if (pNode->m_psTypeName != NULL)
                    {
                        delete pNode->m_psTypeName;
                    }
                    pNode->m_psTypeName = new CExoString(pNode->pLeft->m_psTypeName->CStr());
                    return 0;
                }
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
            {
                if (*pNode->pLeft->m_psTypeName == "vector")
                {
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ADD ||
                        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SUBTRACT)
                    {
                        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_ARITHMETIC_OPERATION_HAS_INVALID_OPERANDS, pNode);
                    }

                    if (m_nCompileSymbolicOutput == 0)
                    {
                        m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_VECTOR_FLOAT;
                        m_nOutputCodeLength += 2;
                    }
                    else
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength, "VF\n");
                        m_nOutputCodeLength += 3;
                    }
                    m_nBinaryCodeLength += 2;

                    m_nStackCurrentDepth -= 4;
                    AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT, pNode->pLeft->m_psTypeName, FALSE);
                    pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT;
                    if (pNode->m_psTypeName != NULL)
                    {
                        delete pNode->m_psTypeName;
                    }
                    pNode->m_psTypeName = new CExoString(pNode->pLeft->m_psTypeName->CStr());
                    return 0;
                }
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                if (*pNode->pRight->m_psTypeName == "vector")
                {
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ADD ||
                        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_SUBTRACT ||
                        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_DIVIDE)
                    {
                        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_ARITHMETIC_OPERATION_HAS_INVALID_OPERANDS, pNode);
                    }

                    if (m_nCompileSymbolicOutput == 0)
                    {
                        m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_FLOAT_VECTOR;
                        m_nOutputCodeLength += 2;
                    }
                    else
                    {
                        sprintf(m_pchOutputCode + m_nOutputCodeLength, "FV\n");
                        m_nOutputCodeLength += 3;
                    }
                    m_nBinaryCodeLength += 2;

                    m_nStackCurrentDepth -= 4;
                    AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT, pNode->pRight->m_psTypeName, FALSE);
                    pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT;
                    if (pNode->m_psTypeName != NULL)
                    {
                        delete pNode->m_psTypeName;
                    }
                    pNode->m_psTypeName = new CExoString(pNode->pRight->m_psTypeName->CStr());
                    return 0;
                }
            }

            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_ARITHMETIC_OPERATION_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_MODULUS)
    {
        if (pNode->pLeft != NULL && pNode->pRight != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT &&
                pNode->pRight->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_MOD;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_OPERAND_INTEGER_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "MODII\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 6;
                }
                m_nBinaryCodeLength += 2;

                --m_nStackCurrentDepth;
                --m_nStackCurrentDepth;
                AddVariableToStack(CSCRIPTCOMPILER_TOKEN_KEYWORD_INT, NULL, FALSE);
                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_ARITHMETIC_OPERATION_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_NEGATION)
    {
        if (pNode->pLeft != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_NEG;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "NEGI\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 5;
                }
                m_nBinaryCodeLength += 2;

                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }

            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_NEG;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_FLOAT;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "NEGF\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 5;
                }
                m_nBinaryCodeLength += 2;

                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;
                return 0;
            }

            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_ARITHMETIC_OPERATION_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_ONES_COMPLEMENT)
    {
        if (pNode->pLeft != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_COMP;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "COMPI\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 6;
                }
                m_nBinaryCodeLength += 2;

                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_ARITHMETIC_OPERATION_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_BOOLEAN_NOT)
    {
        if (pNode->pLeft != NULL)
        {
            if (pNode->pLeft->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_NOT;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_INTEGER;
                    m_nOutputCodeLength += 2;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "NOTI\n");
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 5;
                }
                m_nBinaryCodeLength += 2;

                pNode->nType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
                return 0;
            }
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_ARITHMETIC_OPERATION_HAS_INVALID_OPERANDS, pNode);
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STRUCTURE_DEFINITION)
    {
        if (m_nStructureDefinition != 2)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }
        if (m_nCompileSymbolicOutput != 0)
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "End Struct t%s\n", m_pcStructList[m_nMaxStructures].m_psName.CStr());
            m_nOutputCodeLength += strlen(m_pcStructList[m_nMaxStructures].m_psName.CStr()) + 13;
        }

        m_pcStructList[m_nMaxStructures].m_nFieldEnd = m_nMaxStructureFields - 1;

        int nTotalSize = 0;
        int count;
        for (count = m_pcStructList[m_nMaxStructures].m_nFieldStart;
             count <= m_pcStructList[m_nMaxStructures].m_nFieldEnd;
             ++count)
        {
            m_pcStructFieldList[count].m_nLocation = nTotalSize;

            if (m_pcStructFieldList[count].m_pchType != CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                nTotalSize += 4;
            }
            else
            {
                int count2;
                for (count2 = 0; count2 < m_nMaxStructures; ++count2)
                {
                    if (m_pcStructFieldList[count].m_psStructureName == m_pcStructList[count2].m_psName)
                    {
                        nTotalSize += m_pcStructList[count2].m_nByteSize;
                    }
                }
            }
        }

        m_pcStructList[m_nMaxStructures].m_nByteSize = nTotalSize;
        if (nTotalSize == 0)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }
        m_nStructureDefinition = 0;
        ++m_nMaxStructures;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STRUCTURE_PART)
    {
        m_bInStructurePart = FALSE;

        if (pNode->pLeft != NULL && pNode->pRight != NULL)
        {
            if (pNode->pLeft->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_LEFT_OF_STRUCTURE_PART_NOT_STRUCTURE, pNode);
            }

            int nField = GetStructureField(*pNode->pLeft->m_psTypeName, *pNode->pRight->m_psStringData);
            if (nField < 0)
            {
                return OutputWalkTreeError(nField, pNode);
            }

            pNode->nType = m_pcStructFieldList[nField].m_pchType & 0xff;
            if (pNode->nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                pNode->m_psTypeName = new CExoString(m_pcStructFieldList[nField].m_psStructureName.CStr());
            }

            pNode->nIntegerData = pNode->pLeft->nIntegerData + m_pcStructFieldList[nField].m_nLocation;

            if (m_bAssignmentToVariable == FALSE)
            {
                int nSizeOriginal = GetStructureSize(*pNode->pLeft->m_psTypeName);
                int nSize = 4;
                if (m_pcStructFieldList[nField].m_pchType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                {
                    nSize = GetStructureSize(*pNode->m_psTypeName);
                }
                int nStartComponent = m_pcStructFieldList[nField].m_nLocation;

                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_DESTRUCT;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = CSCRIPTCOMPILER_AUXCODE_TYPE_VOID;
                    m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nSizeOriginal >> 8) & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 3] = (char)(nSizeOriginal & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStartComponent >> 8) & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStartComponent & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 6] = (char)((nSize >> 8) & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 7] = (char)(nSize & 0xff);
                    m_nOutputCodeLength += 8;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                            "DESTRUCT %04x,%04x,%04x\n", nSizeOriginal, nStartComponent, nSize);
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 24;
                }
                m_nBinaryCodeLength += 8;

                int nCutSizeOriginal = nSizeOriginal >> 2;
                int nCutSize = nSize >> 2;
                int nCutStartComponent = nStartComponent >> 2;

                if (nCutSize + nCutStartComponent < nCutSizeOriginal)
                {
                    m_nStackCurrentDepth -= nCutSizeOriginal;
                    m_nStackCurrentDepth += nCutSize + nCutStartComponent;
                }

                for (int count = m_nStackCurrentDepth - nCutSize - nCutStartComponent;
                     count < m_nStackCurrentDepth - nCutStartComponent;
                     ++count)
                {
                    m_pchStackTypes[count] = m_pchStackTypes[count + nCutStartComponent];
                }

                m_nStackCurrentDepth -= nCutStartComponent;
            }
            return 0;
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_FUNCTIONAL_UNIT)
    {
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_FUNCTION)
    {
        if (m_bFunctionImp == FALSE)
        {
            return 0;
        }

        int nReturnValueLevel = m_nGlobalVariables;
        if (m_nFunctionImpReturnType != CSCRIPTCOMPILER_TOKEN_KEYWORD_VOID)
        {
            ++nReturnValueLevel;
        }

        while (m_nOccupiedVariables >= nReturnValueLevel)
        {
            if (m_pcVarStackList[m_nOccupiedVariables].m_nVarType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                int nSize = GetStructureSize(m_pcVarStackList[m_nOccupiedVariables].m_sVarStructureName) >> 2;
                m_nStackCurrentDepth -= nSize;
            }
            else
            {
                --m_nStackCurrentDepth;
            }
            RemoveFromSymbolTableVarStack(m_nOccupiedVariables, m_nStackCurrentDepth, m_nGlobalVariableSize);
            --m_nOccupiedVariables;
        }

        int nLine = pNode->nLine;
        if (pNode->pRight != NULL)
        {
            nLine = pNode->pRight->nLine;
        }

        if (m_nGenerateDebuggerOutput != 0)
        {
            StartLineNumberAtBinaryInstruction(pNode->m_nFile, nLine, m_nBinaryCodeLength);
        }

        int nIdentifier = GetIdentifierByName(m_sFunctionImpName);
        if (nIdentifier == STRREF_CSCRIPTCOMPILER_ERROR_UNDEFINED_IDENTIFIER)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }

        if (m_nCompileSymbolicOutput == 0)
        {
            AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_FUNCTION_EXIT, nIdentifier, 0);
        }
        else
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "FX_%s:\n", m_sFunctionImpName.CStr());
            m_nOutputCodeLength += m_sFunctionImpName.GetLength() + 5;
        }

        int nStackModifier = (m_nStackCurrentDepth - pNode->m_nStackPointer) * 4;
        if (nStackModifier != 0)
        {
            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_MOVSP;
                m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackModifier >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackModifier >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackModifier >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackModifier & 0xff);
                m_nOutputCodeLength += 6;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "MOVSP %08x\n", nStackModifier);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 15;
            }
            m_nBinaryCodeLength += 6;
        }

        if (nReturnValueLevel != m_nGlobalVariables)
        {
            int nStackCurrentDepth = m_nStackCurrentDepth;
            if (m_pcVarStackList[m_nOccupiedVariables].m_nVarType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                int nSize = GetStructureSize(m_pcVarStackList[m_nOccupiedVariables].m_sVarStructureName) >> 2;
                nStackCurrentDepth -= nSize;
            }
            else
            {
                --nStackCurrentDepth;
            }
            RemoveFromSymbolTableVarStack(m_nOccupiedVariables, nStackCurrentDepth, m_nGlobalVariableSize);
        }

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_RETN;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 2;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RET\n");
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 4;
        }
        m_nBinaryCodeLength += 2;

        if (m_nFunctionImpReturnType != CSCRIPTCOMPILER_TOKEN_KEYWORD_VOID)
        {
            if (FoundReturnStatementOnAllBranches(pNode->pRight) == FALSE)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_NOT_ALL_CONTROL_PATHS_RETURN_A_VALUE, pNode);
            }
        }

        if (nReturnValueLevel != m_nGlobalVariables)
        {
            if (m_pcVarStackList[m_nOccupiedVariables].m_nVarType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                int nSize = GetStructureSize(m_pcVarStackList[m_nOccupiedVariables].m_sVarStructureName) >> 2;
                m_nStackCurrentDepth -= nSize;
            }
            else
            {
                --m_nStackCurrentDepth;
            }
            --m_nOccupiedVariables;
        }

        --m_nVarStackRecursionLevel;

        nIdentifier = GetIdentifierByName(m_sFunctionImpName);
        if (nIdentifier < 0)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }
        m_pcIdentifierList[nIdentifier].m_nBinarySourceFinish = m_nBinaryCodeLength;

        m_bFunctionImp = FALSE;

        if (m_nGenerateDebuggerOutput != 0)
        {
            EndLineNumberAtBinaryInstruction(pNode->m_nFile, nLine, m_nBinaryCodeLength);
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_GLOBAL_VARIABLES)
    {
        m_bGlobalVariableDefinition = FALSE;

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_SAVEBP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 2;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "SAVEBP\n");
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 7;
        }
        m_nBinaryCodeLength += 2;

        if (m_bCompileConditionalFile == TRUE)
        {
            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_RSADD;
                m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_INTEGER;
                m_nOutputCodeLength += 2;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RSADDI\n");
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 7;
            }
            m_nBinaryCodeLength += 2;
        }

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JSR;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;

            AddSymbolToQueryList(m_nOutputCodeLength + 2, CSCRIPTCOMPILER_SYMBOL_FUNCTION_ENTRY, 0, 2);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            if (m_bCompileConditionalFile)
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "JSR FE_StartingConditional\n");
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 27;
            }
            else
            {
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "JSR FE_main\n");
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 12;
            }
        }
        m_nBinaryCodeLength += 6;

        if (m_bCompileConditionalFile == TRUE)
        {
            int nStackElementsDown = -(m_nGlobalVariableSize + 12);
            int nSize = 4;
            if (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                nSize = GetStructureSize(m_sFunctionImpReturnStructureName);
            }

            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_CPDOWNSP;
                m_pchOutputCode[m_nOutputCodeLength + 1] = CSCRIPTCOMPILER_AUXCODE_TYPE_VOID;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackElementsDown >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackElementsDown >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackElementsDown >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackElementsDown & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 6] = (char)((nSize >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 7] = (char)(nSize & 0xff);
                m_nOutputCodeLength += 8;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                        "CPDOWNSP %08x,%04x\n", nStackElementsDown, nSize);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 23;
            }
            m_nBinaryCodeLength += 8;

            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_MOVSP;
                m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((-4 >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((-4 >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((-4 >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(-4 & 0xff);
                m_nOutputCodeLength += 6;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "MOVSP %08x\n", -4);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 15;
            }
            m_nBinaryCodeLength += 6;
        }

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_RESTOREBP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 2;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RESTOREBP\n");
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 10;
        }
        m_nBinaryCodeLength += 2;

        int nStackPointer = -m_nGlobalVariableSize;
        if (nStackPointer != 0)
        {
            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_MOVSP;
                m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackPointer >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackPointer >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackPointer >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackPointer & 0xff);
                m_nOutputCodeLength += 6;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "MOVSP %08x\n", nStackPointer);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 15;
            }
            m_nBinaryCodeLength += 6;
        }

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_RETN;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
            m_nOutputCodeLength += 2;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RET\n");
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 4;
        }
        m_nBinaryCodeLength += 2;

        m_pcIdentifierList[m_nOccupiedIdentifiers].m_nBinarySourceFinish = m_nBinaryCodeLength;
        ++m_nOccupiedIdentifiers;
        if (m_nOccupiedIdentifiers >= CSCRIPTCOMPILER_MAX_IDENTIFIERS)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_IDENTIFIER_LIST_FULL, pNode);
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_FUNCTION_IDENTIFIER)
    {
        m_nVarStackVariableType = CSCRIPTCOMPILER_OPERATION_KEYWORD_DECLARATION;
        if (m_bFunctionImp == FALSE)
        {
            return 0;
        }

        if (pNode->pLeft == NULL)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }

        int nTokenType;
        CExoString sTokenStructureName = "";
        if (pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_STRUCT)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT;
            sTokenStructureName = *pNode->pLeft->m_psStringData;
        }
        else if (pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_INT)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
        }
        else if (pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_FLOAT)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;
        }
        else if (pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_STRING)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING;
        }
        else if (pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_OBJECT)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT;
        }
        else if (pNode->pLeft->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_VOID)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_VOID;
        }
        else if (pNode->pLeft->nOperation >= CSCRIPTCOMPILER_OPERATION_KEYWORD_ENGINE_STRUCTURE0 &&
                 pNode->pLeft->nOperation <= CSCRIPTCOMPILER_OPERATION_KEYWORD_ENGINE_STRUCTURE9)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 +
                         (pNode->pLeft->nOperation - CSCRIPTCOMPILER_OPERATION_KEYWORD_ENGINE_STRUCTURE0);
        }
        else
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }

        if (nTokenType != CSCRIPTCOMPILER_TOKEN_KEYWORD_VOID)
        {
            ++m_nOccupiedVariables;
            if (m_bGlobalVariableDefinition != FALSE)
            {
                ++m_nGlobalVariables;
                if (nTokenType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                {
                    m_nGlobalVariableSize += GetStructureSize(sTokenStructureName);
                }
                else
                {
                    m_nGlobalVariableSize += 4;
                }
            }

            m_pcVarStackList[m_nOccupiedVariables].m_psVarName = "#retval";
            m_pcVarStackList[m_nOccupiedVariables].m_nVarType = nTokenType;
            if (nTokenType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                m_pcVarStackList[m_nOccupiedVariables].m_sVarStructureName = sTokenStructureName;
            }
            m_pcVarStackList[m_nOccupiedVariables].m_nVarLevel = m_nVarStackRecursionLevel;
            m_pcVarStackList[m_nOccupiedVariables].m_nVarRunTimeLocation = m_nStackCurrentDepth * 4;

            int nOccupiedVariables = m_nOccupiedVariables;
            int nStackCurrentDepth = m_nStackCurrentDepth;
            int nGlobalVariableSize = m_nGlobalVariableSize;
            AddVariableToStack(nTokenType, &sTokenStructureName, FALSE);
            AddToSymbolTableVarStack(nOccupiedVariables, nStackCurrentDepth, nGlobalVariableSize);
        }

        m_nFunctionImpReturnType = nTokenType;
        m_sFunctionImpReturnStructureName = sTokenStructureName;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_FUNCTION_PARAM_NAME)
    {
        m_nVarStackVariableType = CSCRIPTCOMPILER_OPERATION_KEYWORD_DECLARATION;
        if (m_bFunctionImp == FALSE)
        {
            return 0;
        }

        if (pNode->pRight == NULL)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }

        for (nCount = m_nOccupiedVariables; nCount >= 0; --nCount)
        {
            if (m_pcVarStackList[nCount].m_psVarName == *pNode->m_psStringData &&
                m_pcVarStackList[nCount].m_nVarLevel == m_nVarStackRecursionLevel)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_VARIABLE_ALREADY_USED_WITHIN_SCOPE, pNode);
            }
        }

        int nTokenType;
        CExoString sTokenStructureName = "";
        if (pNode->pRight->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_STRUCT)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT;
            sTokenStructureName = *pNode->pRight->m_psStringData;
        }
        else if (pNode->pRight->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_INT)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_INT;
        }
        else if (pNode->pRight->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_FLOAT)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;
        }
        else if (pNode->pRight->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_STRING)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING;
        }
        else if (pNode->pRight->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_OBJECT)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT;
        }
        else if (pNode->pRight->nOperation == CSCRIPTCOMPILER_OPERATION_KEYWORD_VOID)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_VOID;
        }
        else if (pNode->pRight->nOperation >= CSCRIPTCOMPILER_OPERATION_KEYWORD_ENGINE_STRUCTURE0 &&
                 pNode->pRight->nOperation <= CSCRIPTCOMPILER_OPERATION_KEYWORD_ENGINE_STRUCTURE9)
        {
            nTokenType = CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 +
                         (pNode->pRight->nOperation - CSCRIPTCOMPILER_OPERATION_KEYWORD_ENGINE_STRUCTURE0);
        }
        else
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
        }

        if (nTokenType != CSCRIPTCOMPILER_TOKEN_KEYWORD_VOID)
        {
            ++m_nOccupiedVariables;
            if (m_bGlobalVariableDefinition != FALSE)
            {
                ++m_nGlobalVariables;
                if (nTokenType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                {
                    m_nGlobalVariableSize += GetStructureSize(sTokenStructureName);
                }
                else
                {
                    m_nGlobalVariableSize += 4;
                }
            }

            m_pcVarStackList[m_nOccupiedVariables].m_psVarName = *pNode->m_psStringData;
            m_pcVarStackList[m_nOccupiedVariables].m_nVarType = nTokenType;
            if (nTokenType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                m_pcVarStackList[m_nOccupiedVariables].m_sVarStructureName = sTokenStructureName;
            }
            m_pcVarStackList[m_nOccupiedVariables].m_nVarLevel = m_nVarStackRecursionLevel;
            m_pcVarStackList[m_nOccupiedVariables].m_nVarRunTimeLocation = m_nStackCurrentDepth * 4;

            int nOccupiedVariables = m_nOccupiedVariables;
            int nStackCurrentDepth = m_nStackCurrentDepth;
            int nGlobalVariableSize = m_nGlobalVariableSize;
            AddVariableToStack(nTokenType, &sTokenStructureName, FALSE);
            AddToSymbolTableVarStack(nOccupiedVariables, nStackCurrentDepth, nGlobalVariableSize);
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_FUNCTION_DECLARATION)
    {
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_RETURN)
    {
        if (m_bFunctionImp == FALSE)
        {
            return 0;
        }

        if ((m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_VOID && pNode->pRight != NULL) ||
            (m_nFunctionImpReturnType != CSCRIPTCOMPILER_TOKEN_KEYWORD_VOID && pNode->pRight == NULL))
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_RETURN_TYPE_AND_FUNCTION_TYPE_MISMATCHED, pNode);
        }

        if ((m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_INT) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE1 && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE1) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE2 && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE2) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE3 && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE3) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE4 && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE4) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE5 && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE5) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE6 && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE6) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE7 && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE7) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE8 && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE8) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9 && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9))
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_RETURN_TYPE_AND_FUNCTION_TYPE_MISMATCHED, pNode);
        }

        if ((m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT && pNode->pRight->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT) ||
            (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT && m_sFunctionImpReturnStructureName != *pNode->pRight->m_psTypeName))
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_RETURN_TYPE_AND_FUNCTION_TYPE_MISMATCHED, pNode);
        }

        if (m_nFunctionImpReturnType != CSCRIPTCOMPILER_TOKEN_KEYWORD_VOID)
        {
            int nStackElementsDown = m_nGlobalVariableSize - (m_nStackCurrentDepth * 4);
            int nSize = 4;
            if (m_nFunctionImpReturnType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
            {
                nSize = GetStructureSize(m_sFunctionImpReturnStructureName);
            }

            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_CPDOWNSP;
                m_pchOutputCode[m_nOutputCodeLength + 1] = CSCRIPTCOMPILER_AUXCODE_TYPE_VOID;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackElementsDown >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackElementsDown >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackElementsDown >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackElementsDown & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 6] = (char)((nSize >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 7] = (char)(nSize & 0xff);
                m_nOutputCodeLength += 8;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                        "CPDOWNSP %08x,%04x\n", nStackElementsDown, nSize);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 23;
            }
            m_nBinaryCodeLength += 8;
        }

        pNode->nIntegerData = (m_nFunctionImpAbortStackPointer - m_nStackCurrentDepth) * 4;
        if (pNode->nIntegerData != 0)
        {
            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_MOVSP;
                m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((pNode->nIntegerData >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((pNode->nIntegerData >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((pNode->nIntegerData >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(pNode->nIntegerData & 0xff);
                m_nOutputCodeLength += 6;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "MOVSP %08x\n", pNode->nIntegerData);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 15;
            }
            m_nBinaryCodeLength += 6;
        }

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JMP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;

            int nIdentifier = GetIdentifierByName(m_sFunctionImpName);
            if (nIdentifier == STRREF_CSCRIPTCOMPILER_ERROR_UNDEFINED_IDENTIFIER)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
            }

            AddSymbolToQueryList(m_nOutputCodeLength + 2, CSCRIPTCOMPILER_SYMBOL_FUNCTION_EXIT, nIdentifier, 0);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JMP FX_%s\n", m_sFunctionImpName.CStr());
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + m_sFunctionImpName.GetLength() + 8;
        }
        m_nBinaryCodeLength += 6;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_PRE_INCREMENT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_PRE_DECREMENT)
    {
        if (pNode->pLeft != NULL)
        {
            if (pNode->pLeft->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_OPERAND_MUST_BE_AN_INTEGER_LVALUE, pNode);
            }
            if (pNode->pLeft->nOperation != CSCRIPTCOMPILER_OPERATION_VARIABLE &&
                pNode->pLeft->nOperation != CSCRIPTCOMPILER_OPERATION_STRUCTURE_PART)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_OPERAND_MUST_BE_AN_INTEGER_LVALUE, pNode->pLeft);
            }

            pNode->nType = pNode->pLeft->nType;

            int nStackElementsDown = pNode->pLeft->nIntegerData - (m_nStackCurrentDepth * 4);
            BOOL bOperateOnStackPointer;
            if (pNode->pLeft->nIntegerData < m_nGlobalVariableSize && m_bGlobalVariableDefinition == FALSE)
            {
                bOperateOnStackPointer = FALSE;
                nStackElementsDown = pNode->pLeft->nIntegerData - m_nGlobalVariableSize;
            }
            else
            {
                bOperateOnStackPointer = TRUE;
                nStackElementsDown += 4;
            }

            if (m_nCompileSymbolicOutput == 0)
            {
                if (!bOperateOnStackPointer)
                {
                    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_PRE_INCREMENT)
                    {
                        m_pchOutputCode[pNode->nIntegerData2] = VM_INCIBP;
                    }
                    else
                    {
                        m_pchOutputCode[pNode->nIntegerData2] = VM_DECIBP;
                    }
                }
                m_pchOutputCode[pNode->nIntegerData2 + 2] = (char)((nStackElementsDown >> 24) & 0xff);
                m_pchOutputCode[pNode->nIntegerData2 + 3] = (char)((nStackElementsDown >> 16) & 0xff);
                m_pchOutputCode[pNode->nIntegerData2 + 4] = (char)((nStackElementsDown >> 8) & 0xff);
                m_pchOutputCode[pNode->nIntegerData2 + 5] = (char)(nStackElementsDown & 0xff);
            }
            else
            {
                if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_PRE_INCREMENT)
                {
                    sprintf(m_pchOutputCode + pNode->nIntegerData2, "INCI");
                }
                else
                {
                    sprintf(m_pchOutputCode + pNode->nIntegerData2, "DECI");
                }
                if (bOperateOnStackPointer == TRUE)
                {
                    sprintf(m_pchOutputCode + pNode->nIntegerData2 + 4, "SP ");
                }
                else
                {
                    sprintf(m_pchOutputCode + pNode->nIntegerData2 + 4, "BP ");
                }
                sprintf(m_pchOutputCode + pNode->nIntegerData2 + 7, "%08x\n", nStackElementsDown);
                m_pchOutputCode[pNode->nIntegerData2 + 16] = ' ';
            }
            return 0;
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_POST_INCREMENT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_POST_DECREMENT)
    {
        if (pNode->pLeft != NULL)
        {
            if (pNode->pLeft->nType != CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_OPERAND_MUST_BE_AN_INTEGER_LVALUE, pNode);
            }
            if (pNode->pLeft->nOperation != CSCRIPTCOMPILER_OPERATION_VARIABLE &&
                pNode->pLeft->nOperation != CSCRIPTCOMPILER_OPERATION_STRUCTURE_PART)
            {
                return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_OPERAND_MUST_BE_AN_INTEGER_LVALUE, pNode->pLeft);
            }

            pNode->nType = pNode->pLeft->nType;

            int nStackElementsDown = pNode->pLeft->nIntegerData - (m_nStackCurrentDepth * 4);
            BOOL bOperateOnStackPointer = TRUE;
            if (pNode->pLeft->nIntegerData < m_nGlobalVariableSize && m_bGlobalVariableDefinition == FALSE)
            {
                bOperateOnStackPointer = FALSE;
                nStackElementsDown = pNode->pLeft->nIntegerData - m_nGlobalVariableSize;
            }

            if (m_nCompileSymbolicOutput == 0)
            {
                if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_POST_INCREMENT)
                {
                    if (bOperateOnStackPointer == TRUE)
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_INCISP;
                    }
                    else
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_INCIBP;
                    }
                }
                else
                {
                    if (bOperateOnStackPointer == TRUE)
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_DECISP;
                    }
                    else
                    {
                        m_pchOutputCode[m_nOutputCodeLength] = VM_DECIBP;
                    }
                }
                m_pchOutputCode[m_nOutputCodeLength + 1] = VM_STACK_INTEGER;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackElementsDown >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackElementsDown >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackElementsDown >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackElementsDown & 0xff);
                m_nOutputCodeLength += 6;
            }
            else
            {
                PrintBinaryAddress();
                if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_POST_INCREMENT)
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "INCI");
                }
                else
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "DECI");
                }
                if (bOperateOnStackPointer == TRUE)
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 4, "SP ");
                }
                else
                {
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 4, "BP ");
                }
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 7,
                        "%08x\n", nStackElementsDown);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 16;
            }
            m_nBinaryCodeLength += 6;
            return 0;
        }
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_STATE_IN_COMPILER, pNode);
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CASE)
    {
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_DEFAULT)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_SWITCH_DEFAULT, m_nSwitchIdentifier, 0);
        }
        else
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_SC_DEFAULT_%08x:\n", m_nSwitchIdentifier);
            m_nOutputCodeLength += 22;
        }

        if (m_nSwitchStackDepth + 1 != m_nStackCurrentDepth)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_JUMPING_OVER_DECLARATION_STATEMENTS_DEFAULT_DISALLOWED, pNode);
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_BREAK)
    {
        int nIdentifierBreak;
        if (m_nSwitchIdentifier >= m_nLoopIdentifier)
        {
            nIdentifierBreak = m_nSwitchIdentifier;
        }
        else
        {
            nIdentifierBreak = m_nLoopIdentifier;
        }

        if (nIdentifierBreak == 0)
        {
            return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_BREAK_OUTSIDE_OF_LOOP_OR_CASE_STATEMENT, pNode);
        }

        if (nIdentifierBreak != m_nSwitchIdentifier)
        {
            if (m_nLoopDepth != m_nStackCurrentDepth)
            {
                int nStackChange = (m_nLoopDepth - m_nStackCurrentDepth) * 4;
                if (m_nCompileSymbolicOutput == 0)
                {
                    m_pchOutputCode[m_nOutputCodeLength] = VM_MOVSP;
                    m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
                    m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackChange >> 24) & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackChange >> 16) & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackChange >> 8) & 0xff);
                    m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackChange & 0xff);
                    m_nOutputCodeLength += 6;
                }
                else
                {
                    PrintBinaryAddress();
                    sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "MOVSP %08x\n", nStackChange);
                    m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 15;
                }
                m_nBinaryCodeLength += 6;
            }
        }
        else if (m_nSwitchStackDepth + 1 != m_nStackCurrentDepth)
        {
            int nStackChange = (m_nSwitchStackDepth + 1 - m_nStackCurrentDepth) * 4;
            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_MOVSP;
                m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackChange >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackChange >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackChange >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackChange & 0xff);
                m_nOutputCodeLength += 6;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "MOVSP %08x\n", nStackChange);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 15;
            }
            m_nBinaryCodeLength += 6;
        }

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JMP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;

            AddSymbolToQueryList(m_nOutputCodeLength + 2, CSCRIPTCOMPILER_SYMBOL_BREAK, nIdentifierBreak, 0);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JMP _BR_%08x\n", nIdentifierBreak);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 17;
        }
        m_nBinaryCodeLength += 6;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONTINUE)
    {
        if (m_nLoopDepth != m_nStackCurrentDepth)
        {
            int nStackChange = (m_nLoopDepth - m_nStackCurrentDepth) * 4;
            if (m_nCompileSymbolicOutput == 0)
            {
                m_pchOutputCode[m_nOutputCodeLength] = VM_MOVSP;
                m_pchOutputCode[m_nOutputCodeLength + 1] = 0;
                m_pchOutputCode[m_nOutputCodeLength + 2] = (char)((nStackChange >> 24) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 3] = (char)((nStackChange >> 16) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 4] = (char)((nStackChange >> 8) & 0xff);
                m_pchOutputCode[m_nOutputCodeLength + 5] = (char)(nStackChange & 0xff);
                m_nOutputCodeLength += 6;
            }
            else
            {
                PrintBinaryAddress();
                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "MOVSP %08x\n", nStackChange);
                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 15;
            }
            m_nBinaryCodeLength += 6;
        }

        if (m_nCompileSymbolicOutput == 0)
        {
            m_pchOutputCode[m_nOutputCodeLength] = VM_JMP;
            m_pchOutputCode[m_nOutputCodeLength + 1] = 0;

            AddSymbolToQueryList(m_nOutputCodeLength + 2, CSCRIPTCOMPILER_SYMBOL_CONTINUE, m_nLoopIdentifier, 0);
            m_nOutputCodeLength += 6;
        }
        else
        {
            PrintBinaryAddress();
            sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                    "JMP _CN_%08x\n", m_nLoopIdentifier);
            m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 17;
        }
        m_nBinaryCodeLength += 6;
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_WHILE_CONTINUE)
    {
        if (m_nCompileSymbolicOutput == 0)
        {
            AddSymbolToLabelList(m_nOutputCodeLength, CSCRIPTCOMPILER_SYMBOL_CONTINUE, m_nLoopIdentifier, 0);
        }
        else
        {
            sprintf(m_pchOutputCode + m_nOutputCodeLength, "_CN_%08x:\n", m_nLoopIdentifier);
            m_nOutputCodeLength += 14;
        }
        return 0;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_CONST_DECLARATION)
    {
        return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_CONST_DECLARATION_NOT_ALLOWED, pNode);
    }

    return OutputWalkTreeError(STRREF_CSCRIPTCOMPILER_ERROR_UNKNOWN_OPERATION_IN_SEMANTIC_CHECK, pNode);
}

void CScriptCompiler::RemoveFromSymbolTableVarStack(int nOccupiedIdentifier, int nStackCurrentDepth, int nGlobalVariableSize)
{
    if (m_nCompileSymbolicOutput != 0)
    {
        sprintf(m_pchOutputCode + m_nOutputCodeLength, "Var Out %s at %08x:Loc %05d\n", m_pcVarStackList[nOccupiedIdentifier].m_psVarName.CStr(),
                m_nBinaryCodeLength, nStackCurrentDepth * 4 - nGlobalVariableSize);
        m_nOutputCodeLength += strlen(m_pcVarStackList[nOccupiedIdentifier].m_psVarName.CStr()) + 31;
    }

    if (m_nGenerateDebuggerOutput != 0)
    {
        int nCount = m_nDebugVars - 1;
        while (nCount >= 0)
        {
            if (m_aDebugVarType[nCount] == m_pcVarStackList[nOccupiedIdentifier].m_nVarType && m_aDebugVarName[nCount] == m_pcVarStackList[nOccupiedIdentifier].m_psVarName && m_aDebugVarLocation[nCount] == nStackCurrentDepth * 4 - nGlobalVariableSize)
            {
                if (!(m_pcVarStackList[nOccupiedIdentifier].m_nVarType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT && m_aDebugVarStructure[nCount] != m_pcVarStackList[nOccupiedIdentifier].m_sVarStructureName))
                {
                    if (m_aDebugVarEnd[nCount] == -1)
                    {
                        m_aDebugVarEnd[nCount] = m_nBinaryCodeLength;
                        return;
                    }
                }
            }
            --nCount;
        }
        if (m_aDebugVarType.GetSize() == m_nDebugVars)
        {
            int nNewSize = m_aDebugVarType.GetSize() * 2;
            if (nNewSize <= 16)
            {
                nNewSize = 16;
            }
            m_aDebugVarType.SetSize(nNewSize);
            m_aDebugVarName.SetSize(nNewSize);
            m_aDebugVarStructure.SetSize(nNewSize);
            m_aDebugVarLocation.SetSize(nNewSize);
            m_aDebugVarStart.SetSize(nNewSize);
            m_aDebugVarEnd.SetSize(nNewSize);
            m_aDebugVarResolved.SetSize(nNewSize);
            m_aDebugVarOrder.SetSize(nNewSize);
        }
        m_aDebugVarType[m_nDebugVars] = m_pcVarStackList[nOccupiedIdentifier].m_nVarType;
        m_aDebugVarName[m_nDebugVars] = m_pcVarStackList[nOccupiedIdentifier].m_psVarName;
        if (m_pcVarStackList[nOccupiedIdentifier].m_nVarType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
        {
            m_aDebugVarStructure[m_nDebugVars] = m_pcVarStackList[nOccupiedIdentifier].m_sVarStructureName;
        }
        m_aDebugVarLocation[m_nDebugVars] = nStackCurrentDepth * 4 - nGlobalVariableSize;
        m_aDebugVarStart[m_nDebugVars] = -1;
        m_aDebugVarEnd[m_nDebugVars] = m_nBinaryCodeLength;
        m_aDebugVarResolved[m_nDebugVars] = FALSE;
        m_aDebugVarOrder[m_nDebugVars] = -1;
        ++m_nDebugVars;
    }
}

int CScriptCompiler::GetStructureField(const CExoString& sStructureName, const CExoString& sFieldName)
{
    for (int nCount = 0; nCount < m_nMaxStructures; ++nCount)
    {
        if (sStructureName == m_pcStructList[nCount].m_psName)
        {
            for (int nCount2 = m_pcStructList[nCount].m_nFieldStart; nCount2 <= m_pcStructList[nCount].m_nFieldEnd; ++nCount2)
            {
                if (sFieldName == m_pcStructFieldList[nCount2].m_psVarName)
                {
                    return nCount2;
                }
            }
            return STRREF_CSCRIPTCOMPILER_ERROR_UNDEFINED_FIELD_IN_STRUCTURE;
        }
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNDEFINED_STRUCTURE;
}

BOOL CScriptCompiler::FoundReturnStatementOnAllBranches(CScriptParseTreeNode* pNode)
{
    if (pNode == NULL)
    {
        return FALSE;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_RETURN)
    {
        return TRUE;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_IF_CHOICE)
    {
        if (FoundReturnStatementOnAllBranches(pNode->pLeft) == TRUE &&
            FoundReturnStatementOnAllBranches(pNode->pRight) == TRUE)
        {
            return TRUE;
        }
        return FALSE;
    }

    if (pNode->nOperation == CSCRIPTCOMPILER_OPERATION_COMPOUND_STATEMENT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT_NO_DEBUG ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_STATEMENT_LIST ||
        pNode->nOperation == CSCRIPTCOMPILER_OPERATION_IF_BLOCK)
    {
        if (FoundReturnStatementOnAllBranches(pNode->pLeft) == TRUE)
        {
            return TRUE;
        }
        if (FoundReturnStatementOnAllBranches(pNode->pRight) == TRUE)
        {
            return TRUE;
        }
    }

    return FALSE;
}

void CScriptCompiler::AddStructureToStack(const CExoString& sStructureName, BOOL bGenerateCode)
{
    for (int nCount = 0; nCount < m_nMaxStructures; nCount++)
    {
        if (sStructureName == m_pcStructList[nCount].m_psName)
        {
            for (int nCount2 = m_pcStructList[nCount].m_nFieldStart; nCount2 <= m_pcStructList[nCount].m_nFieldEnd; nCount2++)
            {
                int chType = m_pcStructFieldList[nCount2].m_pchType;

                if (chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT ||
                    chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT ||
                    chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING ||
                    chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT ||
                    (chType >= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 &&
                     chType <= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9))
                {
                    int nStackType = 0;
                    if (chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
                    {
                        nStackType = VM_STACK_INTEGER;
                    }
                    else if (chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
                    {
                        nStackType = VM_STACK_FLOAT;
                    }
                    else if (chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING)
                    {
                        nStackType = VM_STACK_STRING;
                    }
                    else if (chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT)
                    {
                        nStackType = VM_STACK_OBJECT;
                    }
                    else if (chType >= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 &&
                             chType <= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9)
                    {
                        nStackType = VM_STACK_ENGINE_STRUCTURE_FIRST + (chType - CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0);
                    }

                    m_pchStackTypes[m_nStackCurrentDepth] = (char)nStackType;
                    m_nStackCurrentDepth++;

                    if (bGenerateCode == TRUE)
                    {
                        if (m_nCompileSymbolicOutput == 0)
                        {
                            m_pchOutputCode[m_nOutputCodeLength] = VM_RSADD;
                            m_pchOutputCode[m_nOutputCodeLength + 1] = (char)nStackType;
                            m_nOutputCodeLength += 2;
                        }
                        else
                        {
                            PrintBinaryAddress();
                            if (chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT)
                            {
                                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RSADDI\n");
                                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 7;
                            }
                            else if (chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT)
                            {
                                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RSADDF\n");
                                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 7;
                            }
                            else if (chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING)
                            {
                                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RSADDS\n");
                                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 7;
                            }
                            else if (chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT)
                            {
                                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH, "RSADDO\n");
                                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 7;
                            }
                            else if (chType >= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 &&
                                     chType <= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9)
                            {
                                sprintf(m_pchOutputCode + m_nOutputCodeLength + CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH,
                                        "RSADDP%1d\n", chType - CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0);
                                m_nOutputCodeLength += CSCRIPTCOMPILER_SYMBOLIC_ADDRESS_LENGTH + 8;
                            }
                        }
                        m_nBinaryCodeLength += 2;
                    }
                }
                else if (chType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT)
                {
                    AddStructureToStack(m_pcStructFieldList[nCount2].m_psStructureName, bGenerateCode);
                }
            }
        }
    }
}

void CScriptCompiler::ResolveDebuggingInformationForIdentifier(int nIdentifier)
{
    for (int nCount = 0; nCount < m_nDebugLines; ++nCount)
    {
        if (m_aDebugLineResolved[nCount] == FALSE)
        {
            int nLocation = m_aDebugLineStart[nCount];

            if (nLocation >= m_pcIdentifierList[nIdentifier].m_nBinarySourceStart &&
                nLocation < m_pcIdentifierList[nIdentifier].m_nBinarySourceFinish &&
                m_pcIdentifierList[nIdentifier].m_nBinaryDestinationStart != -1)
            {
                int nOffset = m_pcIdentifierList[nIdentifier].m_nBinaryDestinationStart - m_pcIdentifierList[nIdentifier].m_nBinarySourceStart;
                m_aDebugLineStart[nCount] += nOffset;
                m_aDebugLineEnd[nCount] += nOffset;
                m_aDebugLineResolved[nCount] = TRUE;
                m_aDebugLineOrder[m_nResolvedDebugLines] = nCount;
                ++m_nResolvedDebugLines;
            }
        }
    }

    for (int nCount = 0; nCount < m_nDebugVars; ++nCount)
    {
        if (m_aDebugVarResolved[nCount] == FALSE)
        {
            int nLocation = m_aDebugVarStart[nCount];
            if (nLocation == -1)
            {
                nLocation = m_aDebugVarEnd[nCount];
            }

            if (nLocation >= m_pcIdentifierList[nIdentifier].m_nBinarySourceStart &&
                nLocation < m_pcIdentifierList[nIdentifier].m_nBinarySourceFinish &&
                m_pcIdentifierList[nIdentifier].m_nBinaryDestinationStart != -1)
            {
                int nOffset = m_pcIdentifierList[nIdentifier].m_nBinaryDestinationStart - m_pcIdentifierList[nIdentifier].m_nBinarySourceStart;
                if (m_aDebugVarStart[nCount] != -1)
                {
                    m_aDebugVarStart[nCount] += nOffset;
                }
                if (m_aDebugVarEnd[nCount] != -1)
                {
                    m_aDebugVarEnd[nCount] += nOffset;
                }
                m_aDebugVarResolved[nCount] = TRUE;
                m_aDebugVarOrder[m_nResolvedDebugVars] = nCount;
                ++m_nResolvedDebugVars;
            }
        }
    }
}

CExoString CScriptCompiler::GenerateDebuggerTypeAbbreviation(int nType, CExoString sStructureName)
{
    CExoString sReturn = "?";

    if (nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_VOID || nType == CSCRIPTCOMPILER_TOKEN_VOID_IDENTIFIER)
    {
        sReturn = "v";
    }
    else if (nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT || nType == CSCRIPTCOMPILER_TOKEN_FLOAT_IDENTIFIER)
    {
        sReturn = "f";
    }
    else if (nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_INT || nType == CSCRIPTCOMPILER_TOKEN_INTEGER_IDENTIFIER)
    {
        sReturn = "i";
    }
    else if (nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT || nType == CSCRIPTCOMPILER_TOKEN_OBJECT_IDENTIFIER)
    {
        sReturn = "o";
    }
    else if (nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING || nType == CSCRIPTCOMPILER_TOKEN_STRING_IDENTIFIER)
    {
        sReturn = "s";
    }
    else if ((nType >= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 && nType <= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9) ||
             (nType >= CSCRIPTCOMPILER_TOKEN_ENGINE_STRUCTURE0_IDENTIFIER && nType <= CSCRIPTCOMPILER_TOKEN_ENGINE_STRUCTURE9_IDENTIFIER))
    {
        if (nType >= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 && nType <= CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE9)
        {
            sReturn.Format("e%01d", nType - CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0);
        }
        else
        {
            sReturn.Format("e%01d", nType - CSCRIPTCOMPILER_TOKEN_ENGINE_STRUCTURE0_IDENTIFIER);
        }
    }
    else if (nType == CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT || nType == CSCRIPTCOMPILER_TOKEN_STRUCTURE_IDENTIFIER)
    {
        for (int nCount = 0; nCount < m_nMaxStructures; ++nCount)
        {
            if (m_pcStructList[nCount].m_psName == sStructureName)
            {
                sReturn.Format("t%04d", nCount);
            }
        }
    }

    return sReturn;
}
