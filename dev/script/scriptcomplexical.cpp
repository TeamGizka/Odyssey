///////////////////////////////////////////////////////////////////////////////
//  scriptcomplexical.cpp
//
//  The script compiler: characters to tokens.
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include "script.h"
#include "scriptinternal.h"

float CScriptCompiler::ParseFloatFromTokenString()
{
    float fValue = 0.0f;
    float fDecimalPlace = 1.0f;
    float fSign = 1.0f;
    BOOL bDecimal = FALSE;

    for (int nCount = 0; nCount < m_nTokenCharacters; ++nCount)
    {
        char ch = m_pchToken[nCount];

        if (ch == '-' && nCount == 0)
        {
            fSign = -1.0f;
        }

        if (ch >= '0' && ch <= '9')
        {
            if (bDecimal == TRUE)
            {
                fDecimalPlace /= 10.0f;
                fValue += (float)(ch - '0') * fDecimalPlace;
            }
            else if (bDecimal == FALSE)
            {
                fValue = fValue * 10.0f + (float)(ch - '0');
            }
        }

        if (ch == '.')
        {
            bDecimal = TRUE;
        }
    }

    if (fSign < 0.0f)
    {
        fValue *= fSign;
    }

    return fValue;
}

int CScriptCompiler::ParseCharacterNumeric(int ch)
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_INTEGER;
        m_nTokenCharacters = 0;
    }

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_INTEGER ||
        m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_HEX_INTEGER ||
        m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_FLOAT ||
        m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_STRING ||
        m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_IDENTIFIER)
    {
        m_pchToken[m_nTokenCharacters] = (char)ch;
        m_nTokenCharacters++;
        if (m_nTokenCharacters > CSCRIPTCOMPILER_MAX_TOKEN_LENGTH)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_TOKEN_TOO_LONG;
        }
    }
    else
    {
        return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return 0;
}

int CScriptCompiler::ParseCharacterPeriod()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_FLOAT)
    {
        return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }
    else if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_INTEGER)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_FLOAT;
        m_pchToken[m_nTokenCharacters] = '.';
        m_nTokenCharacters++;
        if (m_nTokenCharacters >= CSCRIPTCOMPILER_MAX_TOKEN_LENGTH)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_TOKEN_TOO_LONG;
        }
    }
    else if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_IDENTIFIER)
    {
        int nReturnValue = HandleIdentifierToken();
        if (nReturnValue >= 0)
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_STRUCTURE_PART_SPECIFY;
            nReturnValue = HandleToken();
        }
        return nReturnValue;
    }
    else if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_STRUCTURE_PART_SPECIFY;
        return HandleToken();
    }
    else
    {
        return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return 0;
}

int CScriptCompiler::HandleIdentifierToken()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_IDENTIFIER)
    {
        int nReturnValue = TestIdentifierToken();
        if (nReturnValue != 0)
        {
            return nReturnValue;
        }
    }

    return HandleToken();
}

int CScriptCompiler::HandleToken()
{
    int nReturnValue;

    if (m_bCompileIdentifierList == TRUE)
    {
        nReturnValue = GenerateIdentifierList();
    }
    else
    {
        nReturnValue = GenerateParseTree();
    }

    if (nReturnValue < 0)
    {
        return nReturnValue;
    }

    TokenInitialize();
    return 0;
}

int CScriptCompiler::ParseCharacterAlphabet(int ch)
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_IDENTIFIER;
        m_nTokenCharacters = 0;
    }

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_INTEGER)
    {
        if ((ch == 'x' || ch == 'X') && m_nTokenCharacters == 1 && m_pchToken[0] == '0')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_HEX_INTEGER;
            m_pchToken[1] = (char)ch;
            m_nTokenCharacters = 2;
            return 0;
        }
    }
    else if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_HEX_INTEGER)
    {
        if ((ch >= 'a' && ch <= 'f') || (ch >= 'A' && ch <= 'F'))
        {
            if (ch <= 'F')
            {
                m_pchToken[m_nTokenCharacters] = (char)(ch + 32);
            }
            else
            {
                m_pchToken[m_nTokenCharacters] = (char)ch;
            }
            m_nTokenCharacters++;
            if (m_nTokenCharacters >= CSCRIPTCOMPILER_MAX_TOKEN_LENGTH)
            {
                return STRREF_CSCRIPTCOMPILER_ERROR_TOKEN_TOO_LONG;
            }
            return 0;
        }
    }

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_IDENTIFIER || m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_STRING)
    {
        m_pchToken[m_nTokenCharacters] = (char)ch;
        m_nTokenCharacters++;
        if (m_nTokenCharacters >= CSCRIPTCOMPILER_MAX_TOKEN_LENGTH)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_TOKEN_TOO_LONG;
        }
        return 0;
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterSlash(int chNext)
{
    int nReturnValue = 0;

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '*')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_CCOMMENT;
            nReturnValue = 1;
        }
        else if (chNext == '/')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_CPLUSCOMMENT;
            nReturnValue = 1;
        }
        else if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_DIVIDE;
            int nHandleReturnValue = HandleToken();
            if (nHandleReturnValue < 0)
            {
                return nHandleReturnValue;
            }
            nReturnValue = 1;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_DIVIDE;
            nReturnValue = HandleToken();
        }
    }
    else
    {
        nReturnValue = STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return nReturnValue;
}

int CScriptCompiler::ParseCharacterAmpersand(int chNext)
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '&')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_LOGICAL_AND;
            int nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            return 1;
        }
        else if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_AND;
            int nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            return 1;
        }

        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_BOOLEAN_AND;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterVerticalBar(int chNext)
{
    int nReturnValue = 0;

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '|')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_LOGICAL_OR;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_OR;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_INCLUSIVE_OR;
            nReturnValue = HandleToken();
        }
    }
    else
    {
        nReturnValue = STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return nReturnValue;
}

int CScriptCompiler::ParseCharacterAsterisk(int chNext)
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_MULTIPLY;
            int nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            return 1;
        }

        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_MULTIPLY;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCommentedOutCharacter(int ch)
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_CPLUSCOMMENT)
    {
        if (ch == '\n')
        {
            if (m_bCompileIdentifierList == TRUE)
            {
                if (m_nTokenCharacters >= 2 && m_pchToken[0] == '!')
                {
                    m_pchToken[m_nTokenCharacters] = 0;
                    int nIdentifierOrder = atoi(&m_pchToken[1]);
                    EXOASSERTMSG(nIdentifierOrder == m_nPredefinedIdentifierOrder, "Language Definition File Is Misordered!");
                }
            }
            TokenInitialize();
        }
        else if (m_bCompileIdentifierList == TRUE)
        {
            m_pchToken[m_nTokenCharacters] = (char)ch;
            m_nTokenCharacters++;
            if (m_nTokenCharacters >= CSCRIPTCOMPILER_MAX_TOKEN_LENGTH)
            {
                return STRREF_CSCRIPTCOMPILER_ERROR_TOKEN_TOO_LONG;
            }
        }
    }

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_CCOMMENT)
    {
        if (ch == '*')
        {
            if (m_nTokenCharacters == 0)
            {
                m_nTokenCharacters = 1;
            }
        }
        else if (ch == '/')
        {
            if (m_nTokenCharacters == 1)
            {
                TokenInitialize();
            }
        }
        else
        {
            m_nTokenCharacters = 0;
        }
    }

    return 0;
}

int CScriptCompiler::ParseStringCharacter(int ch, int chNext)
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_STRING)
    {
        if (ch == '\n')
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_UNTERMINATED_STRING_CONSTANT;
        }

        if (ch == '"')
        {
            return HandleToken();
        }

        if (ch == '\\')
        {

            if (chNext == 'n')
            {
                m_pchToken[m_nTokenCharacters] = '\n';
                m_nTokenCharacters++;
                if (m_nTokenCharacters >= CSCRIPTCOMPILER_MAX_TOKEN_LENGTH)
                {
                    return STRREF_CSCRIPTCOMPILER_ERROR_TOKEN_TOO_LONG;
                }
                return 1;
            }
            return 0;
        }

        m_pchToken[m_nTokenCharacters] = (char)ch;
        m_nTokenCharacters++;
        if (m_nTokenCharacters >= CSCRIPTCOMPILER_MAX_TOKEN_LENGTH)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_TOKEN_TOO_LONG;
        }
        return 0;
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterQuotationMark()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_STRING;
        m_nTokenCharacters = 0;
        return 0;
    }
    else if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_STRING)
    {
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterHyphen(int chNext)
{
    int nReturnValue = 0;

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_MINUS;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else if (chNext == '-')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_DECREMENT;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_MINUS;
            nReturnValue = HandleToken();
        }
    }
    else
    {
        nReturnValue = STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return nReturnValue;
}

int CScriptCompiler::ParseCharacterLeftBrace()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_LEFT_BRACE;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterRightBrace()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_RIGHT_BRACE;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterLeftBracket()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_LEFT_BRACKET;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterRightBracket()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_RIGHT_BRACKET;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterLeftSquareBracket()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_LEFT_SQUARE_BRACKET;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterRightSquareBracket()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_RIGHT_SQUARE_BRACKET;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterRightAngle(int chNext)
{
    int nReturnValue = 0;

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_COND_GREATER_EQUAL;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else if (chNext == '>')
        {

            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_SHIFT_RIGHT;
            nReturnValue = 0;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_COND_GREATER_THAN;
            nReturnValue = HandleToken();
        }
    }
    else if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_SHIFT_RIGHT)
    {
        if (chNext == '>')
        {

            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_UNSIGNED_SHIFT_RIGHT;
            nReturnValue = 0;
        }
        else if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_SHIFT_RIGHT;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_SHIFT_RIGHT;
            nReturnValue = HandleToken();
        }
    }
    else if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNSIGNED_SHIFT_RIGHT)
    {
        if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_USHIFT_RIGHT;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_UNSIGNED_SHIFT_RIGHT;
            nReturnValue = HandleToken();
        }
    }
    else
    {
        nReturnValue = STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return nReturnValue;
}

int CScriptCompiler::ParseCharacterLeftAngle(int chNext)
{
    int nReturnValue = 0;

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_COND_LESS_EQUAL;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else if (chNext == '<')
        {

            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_SHIFT_LEFT;
            return 0;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_COND_LESS_THAN;
            nReturnValue = HandleToken();
        }
    }
    else if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_SHIFT_LEFT)
    {
        if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_SHIFT_LEFT;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_SHIFT_LEFT;
            nReturnValue = HandleToken();
        }
    }
    else
    {
        nReturnValue = STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return nReturnValue;
}

int CScriptCompiler::ParseCharacterExclamationPoint(int chNext)
{
    int nReturnValue = 0;

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_COND_NOT_EQUAL;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_BOOLEAN_NOT;
            nReturnValue = HandleToken();
        }
    }
    else
    {
        nReturnValue = STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return nReturnValue;
}

int CScriptCompiler::ParseCharacterEqualSign(int chNext)
{
    int nReturnValue = 0;

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_COND_EQUAL;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_EQUAL;
            nReturnValue = HandleToken();
        }
    }
    else
    {
        nReturnValue = STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return nReturnValue;
}

int CScriptCompiler::ParseCharacterPlusSign(int chNext)
{
    int nReturnValue = 0;

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_PLUS;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else if (chNext == '+')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_INCREMENT;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_PLUS;
            nReturnValue = HandleToken();
        }
    }
    else
    {
        nReturnValue = STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return nReturnValue;
}

int CScriptCompiler::ParseCharacterPercentSign(int chNext)
{
    int nReturnValue = 0;

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_MODULUS;
            nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            nReturnValue = 1;
        }
        else
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_MODULUS;
            nReturnValue = HandleToken();
        }
    }
    else
    {
        nReturnValue = STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return nReturnValue;
}

int CScriptCompiler::ParseCharacterSemicolon()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_SEMICOLON;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterCarat(int chNext)
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        if (chNext == '=')
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_ASSIGNMENT_XOR;
            int nReturnValue = HandleToken();
            if (nReturnValue < 0)
            {
                return nReturnValue;
            }
            return 1;
        }

        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_EXCLUSIVE_OR;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterTilde()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_TILDE;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterComma()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_COMMA;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterEllipsis()
{
    int nReturnValue = 0;

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_IDENTIFIER;
        m_nTokenCharacters = 0;
        m_pchToken[m_nTokenCharacters] = '#';
        ++m_nTokenCharacters;
        if (m_nTokenCharacters >= CSCRIPTCOMPILER_MAX_TOKEN_LENGTH)
        {
            nReturnValue = STRREF_CSCRIPTCOMPILER_ERROR_TOKEN_TOO_LONG;
        }
    }
    else
    {
        nReturnValue = STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
    }

    return nReturnValue;
}

int CScriptCompiler::ParseCharacterQuestionMark()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_QUESTION_MARK;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::ParseCharacterColon()
{
    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_UNKNOWN)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_COLON;
        return HandleToken();
    }

    return STRREF_CSCRIPTCOMPILER_ERROR_UNEXPECTED_CHARACTER;
}

int CScriptCompiler::TestIdentifierToken()
{
    char ch = m_pchToken[m_nTokenCharacters];
    m_pchToken[m_nTokenCharacters] = 0;
    int nSlot = GetHashEntryByName(m_pchToken);
    m_pchToken[m_nTokenCharacters] = ch;

    if (nSlot == STRREF_CSCRIPTCOMPILER_ERROR_UNDEFINED_IDENTIFIER)
    {
        if (m_pchToken[0] == '#')
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_ELLIPSIS_IN_IDENTIFIER;
        }

        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_VARIABLE;
        return 0;
    }

    int nType = m_pcHashTable[nSlot].m_nIdentifierType;
    int nCount = m_pcHashTable[nSlot].m_nIndex;

    if (nType == CSCRIPTCOMPILER_HASH_IDENTIFIER)
    {
        if (m_pcIdentifierList[nCount].m_nIdentifierType == 1)
        {
            m_nTokenStatus = m_pcIdentifierList[nCount].m_nReturnType;
            return 0;
        }

        if (m_pcIdentifierList[nCount].m_nReturnType == CSCRIPTCOMPILER_TOKEN_INTEGER_IDENTIFIER)
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_INTEGER;
        }
        else if (m_pcIdentifierList[nCount].m_nReturnType == CSCRIPTCOMPILER_TOKEN_FLOAT_IDENTIFIER)
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_FLOAT;
        }
        else if (m_pcIdentifierList[nCount].m_nReturnType == CSCRIPTCOMPILER_TOKEN_STRING_IDENTIFIER)
        {
            m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_STRING;
        }

        int nSize = m_pcIdentifierList[nCount].m_psStringData.GetLength();
        for (int nCount2 = 0; nCount2 < nSize; ++nCount2)
        {
            m_pchToken[nCount2] = (m_pcIdentifierList[nCount].m_psStringData.CStr())[nCount2];
        }
        m_nTokenCharacters = nSize;
        return 0;
    }
    else if (nType == CSCRIPTCOMPILER_HASH_KEYWORD)
    {
        m_nTokenStatus = m_pcKeywordList[nCount].m_nToken;
        return 0;
    }

    m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE0 + nCount;
    return 0;
}

int CScriptCompiler::ParseNextCharacter(int ch, int chNext)
{
    if (ch == -1)
    {
        m_nTokenStatus = CSCRIPTCOMPILER_TOKEN_EOF;
        int nReturnValue = HandleToken();
        if (nReturnValue < 0)
        {
            return nReturnValue;
        }
        return 0;
    }

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_CPLUSCOMMENT ||
        m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_CCOMMENT)
    {
        return ParseCommentedOutCharacter(ch);
    }

    if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_STRING)
    {
        return ParseStringCharacter(ch, chNext);
    }

    if (ch >= '0' && ch <= '9')
    {
        return ParseCharacterNumeric(ch);
    }
    else if (ch == '.')
    {
        return ParseCharacterPeriod();
    }
    else if ((ch == 'x' || ch == 'X') &&
             m_nTokenCharacters == 1 &&
             m_pchToken[0] == '0')
    {
        return ParseCharacterAlphabet(ch);
    }
    else if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_INTEGER ||
             m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_FLOAT)
    {
        int nCompiledCharacters = 0;
        if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_FLOAT && ch == 'f')
        {
            nCompiledCharacters = 1;
        }

        int nReturnValue = HandleToken();
        if (nReturnValue < 0)
        {
            return nReturnValue;
        }
        else if (nCompiledCharacters > 0)
        {
            return nCompiledCharacters - 1;
        }
    }

    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_')
    {
        return ParseCharacterAlphabet(ch);
    }
    else if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_IDENTIFIER)
    {
        int nReturnValue = HandleIdentifierToken();
        if (nReturnValue < 0)
        {
            return nReturnValue;
        }
    }
    else if (m_nTokenStatus == CSCRIPTCOMPILER_TOKEN_HEX_INTEGER)
    {
        int nReturnValue = HandleToken();
        if (nReturnValue < 0)
        {
            return nReturnValue;
        }
    }

    if (ch == '/')
    {
        return ParseCharacterSlash(chNext);
    }
    else if (ch == '*')
    {
        return ParseCharacterAsterisk(chNext);
    }
    else if (ch == '&')
    {
        return ParseCharacterAmpersand(chNext);
    }
    else if (ch == '|')
    {
        return ParseCharacterVerticalBar(chNext);
    }

    if (ch == ' ' || ch == '\n' || ch == '\t')
    {
        return 0;
    }

    if (ch == '"')
    {
        return ParseCharacterQuotationMark();
    }
    if (ch == '-')
    {
        return ParseCharacterHyphen(chNext);
    }
    if (ch == '{')
    {
        return ParseCharacterLeftBrace();
    }
    if (ch == '}')
    {
        return ParseCharacterRightBrace();
    }
    if (ch == '(')
    {
        return ParseCharacterLeftBracket();
    }
    if (ch == ')')
    {
        return ParseCharacterRightBracket();
    }
    if (ch == '[')
    {
        return ParseCharacterLeftSquareBracket();
    }
    if (ch == ']')
    {
        return ParseCharacterRightSquareBracket();
    }
    if (ch == '<')
    {
        return ParseCharacterLeftAngle(chNext);
    }
    if (ch == '>')
    {
        return ParseCharacterRightAngle(chNext);
    }
    if (ch == '!')
    {
        return ParseCharacterExclamationPoint(chNext);
    }
    if (ch == '=')
    {
        return ParseCharacterEqualSign(chNext);
    }
    if (ch == '+')
    {
        return ParseCharacterPlusSign(chNext);
    }
    if (ch == '%')
    {
        return ParseCharacterPercentSign(chNext);
    }
    if (ch == ';')
    {
        return ParseCharacterSemicolon();
    }
    if (ch == ',')
    {
        return ParseCharacterComma();
    }
    if (ch == '^')
    {
        return ParseCharacterCarat(chNext);
    }
    if (ch == '~')
    {
        return ParseCharacterTilde();
    }
    if (ch == '#')
    {
        return ParseCharacterEllipsis();
    }
    if (ch == '?')
    {
        return ParseCharacterQuestionMark();
    }
    if (ch == ':')
    {
        return ParseCharacterColon();
    }

    return 0;
}
