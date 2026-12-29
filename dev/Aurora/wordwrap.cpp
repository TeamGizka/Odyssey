#include <windows.h>
#include <malloc.h>
#include <string.h>
#include "fontcache.h"

#define WORDWRAP_OPTION_KINSOKU 0x00000001
#define WORDWRAP_OPTION_WIDE_ONLY 0x00000002
#define WORDWRAP_OPTION_KOREAN 0x00000004

#define WORDWRAP_MAX_TEXT 0x2000
#define CODEPAGE_LATIN1 1252
#define ERROR_CHAR_LATIN1 L'?'
#define ERROR_CHAR_EAST_ASIAN 0x4E9E

#define IsWhiteSpace(wChar) ((wChar) == L'\t' || (wChar) == L'\r' || (wChar) == L' ' || (wChar) == 0x3000)

unsigned int (*GetWidthW)(wchar_t, int);
unsigned int (*Reserved)();
unsigned int g_uCP = CODEPAGE_LATIN1;
unsigned int g_uOption = 0;
BOOL g_bIsNT = FALSE;
wchar_t g_szUniErrChar[2] = { 0 };
char g_szMBErrChar[3] = { 0 };

// PC 0x00647B50
static bool IsNonBeginningChar(wchar_t wChar)
{
    if (!(g_uOption & WORDWRAP_OPTION_KINSOKU))
    {
        return false;
    }
    return wChar == 0xFF0C ||
           wChar == 0xFF0E ||
           wChar == 0xFF1A ||
           wChar == 0xFE30 ||
           wChar == 0xFE50 ||
           wChar == 0x00B7 ||
           wChar == 0xFE56 ||
           wChar == 0xFF5D ||
           wChar == 0x300F ||
           wChar == 0xFE5C ||
           wChar == 0x201D ||
           wChar == 0x003A ||
           wChar == 0x005D ||
           wChar == 0x2022 ||
           wChar == 0x2027 ||
           wChar == 0x2026 ||
           wChar == 0xFE51 ||
           wChar == 0xFE54 ||
           wChar == 0xFE57 ||
           wChar == 0x3011 ||
           wChar == 0x300D ||
           wChar == 0xFE5E ||
           wChar == 0x301E ||
           wChar == 0x003B ||
           wChar == 0x007D ||
           wChar == 0xFF1B ||
           wChar == 0xFF01 ||
           wChar == 0xFE52 ||
           wChar == 0xFE55 ||
           wChar == 0x3015 ||
           wChar == 0x3009 ||
           wChar == 0xFE5A ||
           wChar == 0x2019 ||
           wChar == 0x2032 ||
           wChar == 0x0025 ||
           wChar == 0x00B0 ||
           wChar == 0x2033 ||
           wChar == 0x2103 ||
           wChar == 0x300B ||
           wChar == 0xFF05 ||
           wChar == 0xFF3D ||
           wChar == 0xFFE0 ||
           wChar == 0x2013 ||
           wChar == 0x2014 ||
           wChar == 0xFF61 ||
           wChar == 0xFF64 ||
           wChar == 0x3063 ||
           wChar == 0x3083 ||
           wChar == 0x3085 ||
           wChar == 0x3087 ||
           wChar == 0x30C3 ||
           wChar == 0x30E3 ||
           wChar == 0x30E5 ||
           wChar == 0x30E7 ||
           wChar == 0x3041 ||
           wChar == 0x3043 ||
           wChar == 0x3045 ||
           wChar == 0x3047 ||
           wChar == 0x3049 ||
           wChar == 0x308E ||
           wChar == 0x30A1 ||
           wChar == 0x30A3 ||
           wChar == 0x30A5 ||
           wChar == 0x30A7 ||
           wChar == 0x30A9 ||
           wChar == 0x30EE ||
           wChar == 0x0022 ||
           wChar == 0x0021 ||
           wChar == 0x0029 ||
           wChar == 0x002C ||
           wChar == 0x002E ||
           wChar == 0x003F ||
           wChar == 0x3001 ||
           wChar == 0x3002 ||
           wChar == 0x30FC ||
           wChar == 0xFF09 ||
           wChar == 0xFF1F ||
           wChar == 0xFF70 ||
           wChar == 0xFF9E ||
           wChar == 0xFF9F;
}

// PC 0x00647E40
static bool IsNonEndingChar(wchar_t wChar)
{
    if (!(g_uOption & WORDWRAP_OPTION_KINSOKU))
    {
        return false;
    }
    return wChar == 0x3010 ||
           wChar == 0x300C ||
           wChar == 0xFE5D ||
           wChar == 0x301D ||
           wChar == 0x005B ||
           wChar == 0x3014 ||
           wChar == 0x3008 ||
           wChar == 0xFE59 ||
           wChar == 0x2018 ||
           wChar == 0x2035 ||
           wChar == 0x007B ||
           wChar == 0xFF5B ||
           wChar == 0x300E ||
           wChar == 0xFE5B ||
           wChar == 0x201C ||
           wChar == 0x005C ||
           wChar == 0x0024 ||
           wChar == 0xFFE1 ||
           wChar == 0x300A ||
           wChar == 0xFF04 ||
           wChar == 0xFF3B ||
           wChar == 0xFFE6 ||
           wChar == 0xFFE5 ||
           wChar == 0x0022 ||
           wChar == 0x0028 ||
           wChar == 0xFF08;
}

// PC 0x00647F10
static bool IsEastAsianChar(wchar_t wChar)
{
    if (g_uOption & WORDWRAP_OPTION_KOREAN)
    {
        if ((wChar >= 0x1100 && wChar <= 0x11FF) || (wChar >= 0x3130 && wChar <= 0x318F) ||
            (wChar >= 0xAC00 && wChar <= 0xD7A3))
        {
            return false;
        }
    }
    return (wChar >= 0x1100 && wChar <= 0x11FF) || (wChar >= 0x3000 && wChar <= 0xD7AF) ||
           (wChar >= 0xF900 && wChar <= 0xFAFF) || (wChar >= 0xFF00 && wChar <= 0xFFDC);
}

void WordWrap_SetCallback(unsigned int (*pGetWidthW)(wchar_t, int), unsigned int (*pReserved)())
{
    if (pGetWidthW)
    {
        GetWidthW = pGetWidthW;
    }
    if (pReserved)
    {
        Reserved = pReserved;
    }
}

void WordWrap_SetOption(unsigned int uCP, unsigned int uOption)
{
    g_uCP = uCP;
    g_uOption = uOption;

    OSVERSIONINFOA cVersion;
    cVersion.dwOSVersionInfoSize = sizeof(cVersion);
    GetVersionExA(&cVersion);
    g_bIsNT = cVersion.dwPlatformId == VER_PLATFORM_WIN32_NT;

    // The character the code page gives for one it does not have
    CPINFOEXA cInfo;
    if (!GetCPInfoExA(g_uCP, 0, &cInfo))
    {
        cInfo.UnicodeDefaultChar = 0;
    }
    g_szUniErrChar[0] = cInfo.UnicodeDefaultChar;
    g_szUniErrChar[1] = 0;
    memset(g_szMBErrChar, 0, sizeof(g_szMBErrChar));
    BOOL bUsedDefault;
    WideCharToMultiByte(g_uCP, 0, g_szUniErrChar, -1, g_szMBErrChar, sizeof(g_szMBErrChar), NULL, &bUsedDefault);
}

// PC 0x00647F80
bool WordWrap_CanBreakLineAt(const wchar_t* pChar, const wchar_t* pLineStart)
{
    if (pChar == pLineStart)
    {
        return false;
    }
    wchar_t wChar = *pChar;
    return (wChar == L'\t' || wChar == L'\r' || wChar == L' ' || wChar == 0x3000 || IsEastAsianChar(wChar) ||
            IsEastAsianChar(pChar[-1])) &&
           !IsNonBeginningChar(wChar) && !IsNonEndingChar(pChar[-1]);
}

const wchar_t* WordWrap_FindNonWhiteSpaceForward(const wchar_t* pText)
{
    while (IsWhiteSpace(*pText))
    {
        pText++;
    }
    if (pText && *pText == L'\n')
    {
        pText++;
    }
    return pText && *pText ? pText : NULL;
}

wchar_t* WordWrap_FindNonWhiteSpaceForward(wchar_t* pText, int* pCount)
{
    int nCount;
    int nSkipped = 0;
    if (pCount == NULL)
    {
        pCount = &nCount;
    }
    while (IsWhiteSpace(*pText))
    {
        pText++;
        nSkipped++;
    }
    *pCount = nSkipped;
    if (pText && *pText == L'\n')
    {
        pText++;
        *pCount = nSkipped + 1;
    }
    return pText && *pText ? pText : NULL;
}

const wchar_t* FindNonWhiteSpaceBackward(const wchar_t* pText, const wchar_t* pLineStart)
{
    while (pText >= pLineStart && (IsWhiteSpace(*pText) || *pText == L'\n'))
    {
        pText--;
    }
    return pText >= pLineStart ? pText : NULL;
}

// Gives the start of the line behind the one of the text, and the last character of that one
const wchar_t* WordWrap_FindNextLineW(const wchar_t* pText, unsigned int uWidth, const wchar_t** ppLineEnd, int nParam,
                                      unsigned int* pLineWidth)
{
    if (pText == NULL || GetWidthW == NULL || *pText == 0)
    {
        *ppLineEnd = NULL;
        return NULL;
    }

    unsigned int uLineWidth = 0;
    if (pLineWidth == NULL)
    {
        pLineWidth = &uLineWidth;
    }
    *pLineWidth = 0;

    unsigned int uTotal = 0;
    const wchar_t* pChar = pText;
    while (*pChar != 0 && *pChar != L'\n')
    {
        uTotal += GetWidthW(*pChar, nParam);
        if (uTotal > uWidth)
        {
            break;
        }
        *pLineWidth = uTotal;
        pChar++;
    }

    // Not one character has room, or the line is empty
    if (pChar == pText)
    {
        *ppLineEnd = FindNonWhiteSpaceBackward(pText, pText);
        return WordWrap_FindNonWhiteSpaceForward(pText + 1);
    }

    if (*pChar == L'\n')
    {
        pChar++;
    }

    // The rest of the text has room
    if (uTotal <= uWidth)
    {
        *ppLineEnd = FindNonWhiteSpaceBackward(pChar - 1, pText);
        if (pChar[-1] == L'\n')
        {
            return pChar;
        }
        return *pChar != 0 ? WordWrap_FindNonWhiteSpaceForward(pChar) : NULL;
    }

    const wchar_t* pBreak;
    for (pBreak = pChar; pBreak > pText; pBreak--)
    {
        if (IsWhiteSpace(*pBreak))
        {
            *ppLineEnd = FindNonWhiteSpaceBackward(pBreak, pText);
            return WordWrap_FindNonWhiteSpaceForward(pBreak + 1);
        }
        if (WordWrap_CanBreakLineAt(pBreak, pText))
        {
            break;
        }
    }

    if (pBreak <= pText)
    {
        *ppLineEnd = pChar - 1;
        return pChar;
    }
    *ppLineEnd = pBreak - 1;
    return WordWrap_FindNonWhiteSpaceForward(pBreak);
}

const char* WordWrap_FindNextLineA(const char* pText, unsigned int uWidth, const char** ppLineEnd)
{
    static wchar_t szText[WORDWRAP_MAX_TEXT];

    if (pText == NULL || GetWidthW == NULL || *pText == 0)
    {
        *ppLineEnd = NULL;
        return NULL;
    }

    BOOL bCut = FALSE;
    if (!MultiByteToWideChar(g_uCP, 0, pText, -1, szText, WORDWRAP_MAX_TEXT))
    {
        bCut = GetLastError() == ERROR_INSUFFICIENT_BUFFER;
        if (!bCut)
        {
            *ppLineEnd = NULL;
            return NULL;
        }
    }
    szText[WORDWRAP_MAX_TEXT - 1] = 0;

    // Windows 98 gives the error character for a letter it does not know; its width is that of a letter
    if (!(g_uOption & WORDWRAP_OPTION_WIDE_ONLY) && !g_bIsNT && g_szUniErrChar[0] != 0)
    {
        const char* pSource = pText;
        for (wchar_t* pChar = szText; *pChar != 0; pChar++)
        {
            if (*pChar == g_szUniErrChar[0] && strncmp(pSource, g_szMBErrChar, strlen(g_szMBErrChar)) != 0)
            {
                *pChar = g_uCP == CODEPAGE_LATIN1 ? ERROR_CHAR_LATIN1 : ERROR_CHAR_EAST_ASIAN;
            }
            pSource = CharNextExA((WORD)g_uCP, pSource, 0);
        }
    }

    const wchar_t* pLineEnd = NULL;
    const wchar_t* pNextLine = WordWrap_FindNextLineW(szText, uWidth, &pLineEnd, 0, NULL);
    if (pNextLine == NULL && bCut)
    {
        pNextLine = &szText[WORDWRAP_MAX_TEXT - 1];
    }

    const char* pNext = NULL;
    if (pNextLine)
    {
        pNext = pText;
        for (int nChars = pNextLine - szText; nChars != 0; nChars--)
        {
            pNext = CharNextExA((WORD)g_uCP, pNext, 0);
        }
    }
    if (pLineEnd)
    {
        *ppLineEnd = pText;
        for (int nChars = pLineEnd - szText; nChars != 0; nChars--)
        {
            *ppLineEnd = CharNextExA((WORD)g_uCP, *ppLineEnd, 0);
        }
    }
    else
    {
        *ppLineEnd = NULL;
    }
    return pNext;
}

// Counts the words of a text, or copies them when there is room for them
int WordWrap_TokenizeW(const wchar_t* pText, wchar_t** ppTokens)
{
    int nTokens = 0;
    if (pText)
    {
        int nLength = wcslen(pText);
        const wchar_t* pStart = pText;
        const wchar_t* pChar = pText + 1;
        for (int nChar = 0; nChar < nLength; nChar++)
        {
            if (WordWrap_CanBreakLineAt(pChar, NULL) || *pChar == 0)
            {
                if (ppTokens)
                {
                    int nChars = pChar - pStart;
                    *ppTokens = new wchar_t[nChars + 1];
                    wcsncpy(*ppTokens, pStart, nChars);
                    (*ppTokens)[nChars] = 0;
                    ppTokens++;
                }
                else
                {
                    nTokens++;
                }
                pStart = pChar;
            }
            pChar++;
        }
    }
    return nTokens;
}

int WordWrap_TokenizeA(const char* pText, char** ppTokens)
{
    int nTokens = 0;
    if (pText)
    {
        int nSize = MultiByteToWideChar(g_uCP, 0, pText, -1, NULL, 0);
        wchar_t* pWide = (wchar_t*)_alloca(nSize * sizeof(wchar_t));
        if (MultiByteToWideChar(g_uCP, 0, pText, -1, pWide, nSize))
        {
            int nLength = wcslen(pWide);
            const wchar_t* pStart = pWide;
            const wchar_t* pChar = pWide + 1;
            for (int nChar = 0; nChar < nLength; nChar++)
            {
                if (WordWrap_CanBreakLineAt(pChar, NULL) || *pChar == 0)
                {
                    if (ppTokens)
                    {
                        int nChars = pChar - pStart;
                        int nBytes = WideCharToMultiByte(g_uCP, 0, pStart, nChars, NULL, 0, NULL, NULL);
                        *ppTokens = new char[nBytes + 1];
                        WideCharToMultiByte(g_uCP, 0, pStart, nChars, *ppTokens, nBytes, NULL, NULL);
                        (*ppTokens)[nBytes] = 0;
                        ppTokens++;
                    }
                    else
                    {
                        nTokens++;
                    }
                    pStart = pChar;
                }
                pChar++;
            }
        }
    }
    return nTokens;
}

void WordWrap_ClearTokensW(wchar_t** ppTokens)
{
    if (ppTokens)
    {
        for (wchar_t** ppToken = ppTokens; *ppToken; ppToken++)
        {
            delete[] *ppToken;
        }
        delete[] ppTokens;
    }
}

void WordWrap_ClearTokensA(char** ppTokens)
{
    if (ppTokens)
    {
        for (char** ppToken = ppTokens; *ppToken; ppToken++)
        {
            delete[] *ppToken;
        }
        delete[] ppTokens;
    }
}

void WordWrap_InitTokensW(wchar_t**& ppTokens, int nTokens)
{
    if (ppTokens == NULL)
    {
        ppTokens = new wchar_t*[nTokens + 1];
        ppTokens[nTokens] = NULL;
    }
}

void WordWrap_InitTokensA(char**& ppTokens, int nTokens)
{
    if (ppTokens == NULL)
    {
        ppTokens = new char*[nTokens + 1];
        ppTokens[nTokens] = NULL;
    }
}

// A text whose words are copied into one buffer
class WordWrap_String
{
public:
    WordWrap_String();
    WordWrap_String(const char* pText);
    ~WordWrap_String();

    int Tokenize(char** ppTokens);
    int TokenizeA(char** ppTokens);
    int TokenizeW(wchar_t** ppTokens);
    void ClearTokens(char** ppTokens);
    void InitTokens(char**& ppTokens, int nTokens);

    const char* m_pText;
    int m_nTokens;
    void* m_pBuffer;
};

WordWrap_String::WordWrap_String()
{
    m_pText = NULL;
    m_nTokens = 0;
    m_pBuffer = NULL;
}

WordWrap_String::WordWrap_String(const char* pText)
{
    m_pText = pText;
    m_nTokens = 0;
    m_pBuffer = NULL;
}

WordWrap_String::~WordWrap_String()
{
}

int WordWrap_String::Tokenize(char** ppTokens)
{
    if (m_pText == NULL)
    {
        return 0;
    }
    return TokenizeA(ppTokens);
}

int WordWrap_String::TokenizeA(char** ppTokens)
{
    if (ppTokens)
    {
        if (m_pBuffer)
        {
            operator delete(m_pBuffer);
        }
        m_pBuffer = new char[strlen(m_pText) + m_nTokens];
    }
    int nTokens = 0;
    int nSize = MultiByteToWideChar(g_uCP, 0, m_pText, -1, NULL, 0);
    wchar_t* pWide = (wchar_t*)_alloca(nSize * sizeof(wchar_t));
    if (MultiByteToWideChar(g_uCP, 0, m_pText, -1, pWide, nSize))
    {
        char* pToken = (char*)m_pBuffer;
        int nLength = wcslen(pWide);
        const wchar_t* pStart = pWide;
        const wchar_t* pChar = pWide + 1;
        for (int nChar = 0; nChar < nLength; nChar++)
        {
            if (WordWrap_CanBreakLineAt(pChar, NULL) || *pChar == 0)
            {
                if (ppTokens)
                {
                    int nChars = pChar - pStart;
                    int nBytes = WideCharToMultiByte(g_uCP, 0, pStart, nChars, NULL, 0, NULL, NULL);
                    *ppTokens = pToken;
                    WideCharToMultiByte(g_uCP, 0, pStart, nChars, pToken, nBytes, NULL, NULL);
                    (*ppTokens)[nBytes] = 0;
                    ppTokens++;
                    pToken += nBytes + 1;
                }
                else
                {
                    nTokens++;
                }
                pStart = pChar;
            }
            pChar++;
        }
    }
    return nTokens;
}

int WordWrap_String::TokenizeW(wchar_t** ppTokens)
{
    if (ppTokens)
    {
        if (m_pBuffer)
        {
            operator delete(m_pBuffer);
        }
        m_pBuffer = new wchar_t[wcslen((const wchar_t*)m_pText) + m_nTokens];
    }
    wchar_t* pToken = (wchar_t*)m_pBuffer;
    const wchar_t* pStart = (const wchar_t*)m_pText;
    int nTokens = 0;
    int nLength = wcslen(pStart);
    const wchar_t* pChar = (const wchar_t*)(m_pText + 1);
    for (int nChar = 0; nChar < nLength; nChar++)
    {
        if (WordWrap_CanBreakLineAt(pChar, NULL) || *pChar == 0)
        {
            if (ppTokens)
            {
                int nChars = pChar - pStart;
                *ppTokens = pToken;
                wcsncpy(pToken, pStart, nChars);
                (*ppTokens)[nChars] = 0;
                ppTokens++;
                pToken += nChars + 1;
            }
            else
            {
                nTokens++;
            }
            pStart = pChar;
        }
        pChar++;
    }
    return nTokens;
}

void WordWrap_String::ClearTokens(char** ppTokens)
{
    if (m_pBuffer)
    {
        operator delete(m_pBuffer);
    }
    if (ppTokens)
    {
        delete[] ppTokens;
    }
}

void WordWrap_String::InitTokens(char**& ppTokens, int nTokens)
{
    if (ppTokens == NULL)
    {
        ppTokens = new char*[nTokens + 1];
        ppTokens[nTokens] = NULL;
        m_nTokens = nTokens;
    }
}
