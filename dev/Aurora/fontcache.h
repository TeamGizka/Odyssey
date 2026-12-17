#ifndef FONTCACHE_H
#define FONTCACHE_H

struct CharPair
{
    wchar_t m_wChar;
    unsigned char m_nFontID;
};

struct CharInfo
{
    unsigned char m_nCacheState;
    unsigned char m_abReserved1[9];
    char m_nABCWidthA;
    char m_nABCWidthB;
    char m_nABCWidthC;
};

class CMetaFont
{
public:
    int IsEaChar(wchar_t wChar) const;
    unsigned char GetFontID(wchar_t wChar) const;
    float GetHeight() const;

    int m_nReserved0;
    float m_fScale;
    float m_fEaScale;
};

class CFontCache
{
public:
    CharInfo* GetChar(const CharPair& cPair);
    int PreloadChars(wchar_t* sChars, const CMetaFont* pMetaFont);

    static int m_iOutstandingResourceRequests;
};

class CResourceLoader
{
public:
    static void ProcessRequests();
};

struct IDirect3DDevice9;

void DisplayPackedFontTextIfReady(IDirect3DDevice9* pDevice, CFontCache* pFontCache,
                                  const CMetaFont* pMetaFont, wchar_t* sText, unsigned int nColor,
                                  float fX, float fY, float fScaleX, float fScaleY);
bool WordWrap_CanBreakLineAt(const wchar_t* pChar, const wchar_t* pLineStart);

#endif
