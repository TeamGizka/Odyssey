#ifndef XFONTMANAGER_H
#define XFONTMANAGER_H

class CMetaFont;
class CFontCache;

#define MAX_CACHED_FONTS 8
#define MAX_CACHED_FONT_NAME 16

class CCacheFontManager
{
public:
    CCacheFontManager();
    ~CCacheFontManager();

    void Clean();
    int GetFontIndex(char* sFontName);
    void CreateInstance(int nFont);
    int LoadFont(char* sFontName);
    CFontCache* GetFontCache(int nFont);
    CMetaFont* GetMetaFont(int nFont);
    char* GetFontName(int nFont);

    CMetaFont* m_apMetaFonts[MAX_CACHED_FONTS];
    CFontCache* m_apFontCaches[MAX_CACHED_FONTS];
    char m_asFontNames[MAX_CACHED_FONTS][MAX_CACHED_FONT_NAME];
    int m_nNumFonts;
};

#endif
