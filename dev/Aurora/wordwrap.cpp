#include "fontcache.h"

#define WORDWRAP_OPTION_KINSOKU 0x00000001
#define WORDWRAP_OPTION_KOREAN 0x00000004

unsigned int g_uOption;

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
