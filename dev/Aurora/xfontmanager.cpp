#include <windows.h>
#include <string.h>
#include <d3d9.h>
#include "exobase.h"
#include "exoresman.h"
#include "aurrenderdx.h"
#include "fontcache.h"
#include "xfontmanager.h"

#define FONTCACHE_TEXTURE_SIZE 1024
#define FONTCACHE_TEXTURE_DEPTH 2
#define FONTCACHE_CELL_SIZE 32

static wchar_t s_sPreloadChars[] = L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-+=`'\",.!@#$%^&*()<>:;/\\?";

// PC 0x00647720
CCacheFontManager::CCacheFontManager()
{
    m_nNumFonts = 0;
    memset(m_apFontCaches, 0, sizeof(m_apFontCaches));
    memset(m_apMetaFonts, 0, sizeof(m_apMetaFonts));
}

CCacheFontManager::~CCacheFontManager()
{
}

// PC 0x00647770
void CCacheFontManager::Clean()
{
    OutputDebugStringA("BEGIN CCacheFontManager::Clean()\n");
    CResourceLoader::ResourceQueueClose();
    if (m_apFontCaches[0] != NULL)
    {
        m_apFontCaches[0]->Release();
        m_apFontCaches[0] = NULL;
    }
    for (int nFont = 0; nFont < m_nNumFonts; nFont++)
    {
        m_apFontCaches[nFont] = NULL;
    }
    MetaFontCollection::Close();
    CloseOpenFileHandles();
    m_nNumFonts = 0;
    OutputDebugStringA("END CCacheFontManager::Clean()\n");
}

// PC 0x006477F0
int CCacheFontManager::GetFontIndex(char* sFontName)
{
    for (int nFont = 0; nFont < m_nNumFonts; nFont++)
    {
        if (_stricmp(m_asFontNames[nFont], sFontName) == 0)
        {
            return nFont;
        }
    }
    return -1;
}

// PC 0x00647840
void CCacheFontManager::CreateInstance(int nFont)
{
    if (m_apFontCaches[nFont] == NULL && D3DRender::cm_lpd3dDevice != NULL)
    {
        if (m_apFontCaches[0] == NULL)
        {
            m_apFontCaches[0] = CFontCache::CreateInstance(FONTCACHE_TEXTURE_SIZE, FONTCACHE_TEXTURE_SIZE,
                                                           FONTCACHE_TEXTURE_DEPTH, D3DRender::cm_lpd3dDevice,
                                                           FONTCACHE_CELL_SIZE, FONTCACHE_CELL_SIZE);
        }
        m_apFontCaches[nFont] = m_apFontCaches[0];
        OptimizeFileAccessByKeepingFileHandle();
        CResourceLoader::ResourceQueueInit();
    }
}

// PC 0x00647890
int CCacheFontManager::LoadFont(char* sFontName)
{
    if (sFontName == NULL)
    {
        return -1;
    }

    int nFont = GetFontIndex(sFontName);
    if (nFont != -1)
    {
        CreateInstance(nFont);
        return nFont;
    }

    if (m_nNumFonts >= MAX_CACHED_FONTS)
    {
        return -1;
    }

    CreateInstance(m_nNumFonts);

    CExoString sFile;
    sFile.Format("LOCALIZEDFONTS:%s", sFontName);
    sFile = g_pExoBase->GetExoAliasList()->ResolveFileName(sFile, RESTYPE_INI, TRUE);
    if (MetaFontCollection::Init(sFile.CStr(), m_nNumFonts) < 0)
    {
        sFile.Format("HD0:fonts\\%s", sFontName);
        sFile = g_pExoBase->GetExoAliasList()->ResolveFileName(sFile, RESTYPE_INI, TRUE);
        MetaFontCollection::Init(sFile.CStr(), m_nNumFonts);
    }
    OptimizeFileAccessByKeepingFileHandle();

    m_apMetaFonts[m_nNumFonts] = MetaFontCollection::GetMetaFont((unsigned char)m_nNumFonts);
    strncpy(m_asFontNames[m_nNumFonts], sFontName, MAX_CACHED_FONT_NAME - 1);
    m_asFontNames[m_nNumFonts][MAX_CACHED_FONT_NAME - 1] = '\0';

    if (m_apMetaFonts[m_nNumFonts] != NULL && m_apFontCaches[m_nNumFonts] != NULL)
    {
        while (m_apFontCaches[m_nNumFonts]->PreloadChars(s_sPreloadChars, m_apMetaFonts[m_nNumFonts]))
        {
            CResourceLoader::ProcessRequests();
            if (CFontCache::m_iOutstandingResourceRequests > 0)
            {
                SleepEx(1, TRUE);
            }
        }
    }

    return m_nNumFonts++;
}

// PC 0x00647AE0
CFontCache* CCacheFontManager::GetFontCache(int nFont)
{
    if (nFont < 0 || nFont >= m_nNumFonts)
    {
        return NULL;
    }
    CreateInstance(nFont);
    return m_apFontCaches[nFont];
}

// PC 0x00647B10
CMetaFont* CCacheFontManager::GetMetaFont(int nFont)
{
    if (nFont < 0 || nFont >= m_nNumFonts)
    {
        return NULL;
    }
    return m_apMetaFonts[nFont];
}

// PC 0x00647B30
char* CCacheFontManager::GetFontName(int nFont)
{
    if (nFont < 0 || nFont >= m_nNumFonts)
    {
        return NULL;
    }
    return m_asFontNames[nFont];
}
