#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <d3d9.h>
#include "exobase.h"
#include "fontcache.h"
#include "../Math3D/math3d.h"

typedef std::map<const char*, void*> FileHandleMap;

FileHandleMap g_mapFileNameHandle;
DWORD g_dwSectorSize = FONTCACHE_SECTOR_SIZE;

int CFontCache::m_iOutstandingResourceRequests = 0;
MetaFontMap* MetaFontCollection::ms_pmapMetaFont = NULL;
RegisteredFontMap* MetaFontCollection::ms_pmapRegisteredFonts = NULL;
int MetaFontCollection::ms_iFontRegistered = 0;
ResourceMap* CResourceLoader::m_pResourceMap = NULL;
int CResourceLoader::m_iMaxLoad = 20;

// PC 0x00644F00
void Callback::CallbackBitmap()
{
    if (m_pFontCache != NULL)
    {
        CharInfo* pInfo = m_pFontCache->GetChar(m_cPair);
        if (pInfo != NULL)
        {
            D3DLOCKED_RECT cLocked;
            m_pFontCache->m_pTexture->LockRect(0, &cLocked, NULL, 0);
            DWORD* pPixel = (DWORD*)((unsigned char*)cLocked.pBits + pInfo->m_nY * cLocked.Pitch + pInfo->m_nX * 4);
            DWORD* pRow = pPixel;
            unsigned char aMasks[4];
            aMasks[0] = 0x03;
            aMasks[1] = 0x0C;
            aMasks[2] = 0x30;
            aMasks[3] = 0xC0;
            volatile unsigned int nPixel = 0;
            for (nPixel = 0; nPixel < m_nBitmapSize; nPixel++)
            {
                unsigned char nValue = m_pBitmapData[m_nBitmapOffset + nPixel];
                nValue &= aMasks[m_nChannel];
                nValue >>= 2 * m_nChannel;
                nValue *= 85;
                if (nValue != 0)
                {
                    *pPixel = (nValue << 24) | (nValue << 16) | (nValue << 8) | nValue;
                }
                else
                {
                    *pPixel = 0;
                }
                pPixel++;
                unsigned int nWidth = m_pFontCache->m_nCellWidth;
                if (((nPixel + 1) & (nWidth - 1)) == 0)
                {
                    pRow = (DWORD*)((unsigned char*)pRow + cLocked.Pitch);
                    pPixel = pRow;
                }
            }
            if (pInfo->m_nABCWidthB != 0xFF)
            {
                pInfo->m_nCacheState = 0;
            }
            m_pFontCache->m_pTexture->UnlockRect(0);
        }
    }
    CFontCache::m_iOutstandingResourceRequests--;
    free(m_pBitmapData);
    free(this);
}

// PC 0x00646140
int Callback::CallbackFontInfo()
{
    BOOL bQueued = TRUE;
    if (m_pFontCache != NULL)
    {
        CharInfo* pInfo = m_pFontCache->GetChar(m_cPair);
        if (pInfo != NULL)
        {
            unsigned char* pData = m_pFontInfoData + m_nFontInfoOffset;
            pInfo->m_nABCWidthA = pData[5];
            pInfo->m_nABCWidthB = pData[6];
            pInfo->m_nABCWidthC = pData[7];
            m_nChannel = pData[4];
            if (pInfo->m_nABCWidthA == 0 && pInfo->m_nABCWidthB == 0 && pInfo->m_nABCWidthC == 0)
            {
                pInfo->m_nCacheState = 0;
                bQueued = FALSE;
            }
            else
            {
                MetaFontCollection::GetFontInfo(m_cPair.m_nFontID);
                m_nBitmapSize = m_pFontCache->m_nCellWidth * m_pFontCache->m_nCellHeight;
                CResourceLoader::ResourceRequest(*(unsigned int*)pData, m_nBitmapSize, this);
            }
        }
        else
        {
            bQueued = FALSE;
        }
        free(m_pFontInfoData);
    }
    else
    {
        free(m_pFontInfoData);
        bQueued = FALSE;
    }
    CFontCache::m_iOutstandingResourceRequests--;
    return bQueued;
}

void CResourceLoader::ResourceRequest(unsigned long nOffset, unsigned long nSize, Callback* pCallback)
{
    Resource cResource;
    cResource.m_nOffset = nOffset;
    cResource.m_nSize = nSize;
    cResource.m_pCallback = pCallback;
    m_pResourceMap->insert(cResource);
}

void Callback::DoCallBack()
{
    if (m_nState == 1)
    {
        CallbackBitmap();
    }
    else if (CallbackFontInfo() == 1)
    {
        m_nState = 1;
    }
    else
    {
        free(this);
    }
}

CList::CList()
{
    m_pTail = NULL;
    m_pHead = NULL;
}

CList::~CList()
{
    Clear();
}

// PC 0x00642A00
void CList::Clear()
{
    ListNode* pNode = m_pHead;
    while (pNode != NULL)
    {
        ListNode* pDelete = pNode;
        pNode = pNode->m_pNext;
        free(pDelete);
    }
    m_pHead = NULL;
    m_pTail = NULL;
}

void CList::InsertNode(ListNode* pNode)
{
    pNode->m_pPrev = NULL;
    if (m_pHead != NULL)
    {
        pNode->m_pNext = m_pHead;
        m_pHead->m_pPrev = pNode;
        m_pHead = pNode;
    }
    else
    {
        pNode->m_pNext = NULL;
        m_pHead = pNode;
        m_pTail = pNode;
    }
}

void CList::MoveNodeToFront(ListNode* pNode)
{
    if (m_pHead != m_pTail && pNode != NULL && pNode != m_pHead)
    {
        pNode->m_pPrev->m_pNext = pNode->m_pNext;
        if (pNode == m_pTail)
        {
            m_pTail = m_pTail->m_pPrev;
        }
        else
        {
            pNode->m_pNext->m_pPrev = pNode->m_pPrev;
        }
        pNode->m_pPrev = NULL;
        pNode->m_pNext = m_pHead;
        m_pHead->m_pPrev = pNode;
        m_pHead = pNode;
    }
}

void CList::MoveNodeToBack(ListNode* pNode)
{
    if (m_pTail != pNode && pNode != NULL && m_pHead != m_pTail)
    {
        pNode->m_pNext->m_pPrev = pNode->m_pPrev;
        if (m_pHead != pNode)
        {
            pNode->m_pPrev->m_pNext = pNode->m_pNext;
        }
        else
        {
            m_pHead = pNode->m_pNext;
        }
        pNode->m_pNext = NULL;
        pNode->m_pPrev = m_pTail;
        m_pTail->m_pNext = pNode;
        m_pTail = pNode;
    }
}

// PC 0x006467A0
CFontCache::CFontCache(unsigned long nWidth, unsigned long nHeight, unsigned long nDepth, IDirect3DDevice9* pDevice,
                       unsigned long nCellWidth, unsigned long nCellHeight)
{
    m_nWidth = nWidth;
    m_nHeight = nHeight;
    m_nDepth = nDepth;
    m_pDevice = pDevice;
    m_nCellWidth = nCellWidth;
    m_nCellHeight = nCellHeight;
    m_nUsedCells = 0;
    m_nCellsPerRow = nWidth / nCellWidth;
    m_nMaxCells = m_nCellsPerRow * (nHeight / nCellHeight);

    if (SUCCEEDED(pDevice->CreateTexture(nWidth, nHeight, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &m_pTexture, NULL)) &&
        m_pTexture != NULL)
    {
        D3DLOCKED_RECT cLocked;
        m_pTexture->LockRect(0, &cLocked, NULL, 0);
        memset(cLocked.pBits, 0, cLocked.Pitch * nHeight);
        m_pTexture->UnlockRect(0);
    }

    m_mapChars.clear();
    m_nRefCount = 1;
}

// PC 0x00646DD0
CFontCache::~CFontCache()
{
    m_pTexture->Release();
    ClearCache();
}

void CFontCache::ClearCache()
{
    m_nUsedCells = 0;
    m_lstCache.Clear();
    m_mapChars.clear();
    m_iOutstandingResourceRequests = 0;
}

void CFontCache::AddRef()
{
    m_nRefCount++;
}

// PC 0x00647630
void CFontCache::Release()
{
    if (--m_nRefCount == 0)
    {
        delete this;
    }
}

// PC 0x006468B0
CFontCache* CFontCache::CreateInstance(unsigned long nWidth, unsigned long nHeight, unsigned long nDepth,
                                       IDirect3DDevice9* pDevice, unsigned long nCellWidth, unsigned long nCellHeight)
{
    return new CFontCache(nWidth, nHeight, nDepth, pDevice, nCellWidth, nCellHeight);
}

int CFontCache::FindFontInfoOffset(const CharPair& cPair)
{
    return cPair.m_wChar * 8;
}

void CFontCache::MoveCharToBack(CharPair& cPair)
{
    CharInfoMap::iterator it = m_mapChars.find(cPair);
    if (it != m_mapChars.end())
    {
        m_lstCache.MoveNodeToBack(it->second.m_pListNode);
    }
}

// PC 0x00643E00
CharInfo* CFontCache::GetChar(const CharPair& cPair)
{
    CharInfoMap::iterator it = m_mapChars.find(cPair);
    if (it == m_mapChars.end())
        return NULL;
    m_lstCache.MoveNodeToFront(it->second.m_pListNode);
    return &it->second;
}

// PC 0x00646E60
CharInfo* CFontCache::PutInCache(const CharPair& cPair)
{
    CharInfo cInfo;
    cInfo.m_nABCWidthA = -1;
    cInfo.m_nABCWidthB = -1;
    cInfo.m_nABCWidthC = -1;
    cInfo.m_cPair = cPair;
    cInfo.m_nCacheState = FONTCACHE_CHAR_NOT_LOADED;
    cInfo.m_nReserved24 = 0;
    int bNewCell = FALSE;
    if (m_nUsedCells < m_nMaxCells)
    {
        cInfo.m_nPage = 0;
        cInfo.m_nX = (unsigned short)((m_nUsedCells % m_nCellsPerRow) * m_nCellWidth);
        cInfo.m_nY = (unsigned short)((m_nUsedCells / m_nCellsPerRow) * m_nCellHeight);
        cInfo.m_nBitmapOffset = cInfo.m_nX + m_nWidth * cInfo.m_nY;
        m_nUsedCells++;
        bNewCell = TRUE;
    }
    else
    {
        CharInfo* pOldest = m_lstCache.m_pTail->m_pData;
        cInfo.m_nX = pOldest->m_nX;
        cInfo.m_nY = pOldest->m_nY;
        cInfo.m_nBitmapOffset = pOldest->m_nBitmapOffset;
        cInfo.m_nPage = pOldest->m_nPage;
        CharPair cOldPair = pOldest->m_cPair;
        m_mapChars.erase(cOldPair);
    }
    m_mapChars.insert(CharInfoMap::value_type(cPair, cInfo));
    unsigned long nOffset = cPair.m_wChar * 8;
    Callback* pCallback = (Callback*)malloc(sizeof(Callback));
    pCallback->m_nFontInfoSize = 4;
    pCallback->m_nBitmapSize = 4;
    pCallback->m_pFontCache = this;
    pCallback->m_pFontInfoData = NULL;
    pCallback->m_pBitmapData = NULL;
    pCallback->m_cPair = cPair;
    pCallback->m_nState = 0;

    Resource cResource;
    cResource.m_nOffset = nOffset;
    cResource.m_nSize = 4;
    cResource.m_pCallback = pCallback;
    CResourceLoader::m_pResourceMap->insert(cResource);

    if (bNewCell == TRUE)
    {
        ListNode* pNode = (ListNode*)malloc(sizeof(ListNode));
        pNode->m_pPrev = NULL;
        CharInfo* pNewInfo = &m_mapChars.find(cPair)->second;
        pNode->m_pData = pNewInfo;
        pNewInfo->m_pListNode = pNode;
        if (m_lstCache.m_pHead == NULL)
        {
            pNode->m_pPrev = NULL;
            pNode->m_pNext = NULL;
            m_lstCache.m_pHead = pNode;
            m_lstCache.m_pTail = pNode;
        }
        else
        {
            pNode->m_pPrev = NULL;
            pNode->m_pNext = m_lstCache.m_pHead;
            m_lstCache.m_pHead->m_pPrev = pNode;
            m_lstCache.m_pHead = pNode;
        }
    }
    else
    {
        ListNode* pNode = m_lstCache.m_pTail;
        pNode->m_pNext = NULL;
        CharInfo* pNewInfo = &m_mapChars.find(cPair)->second;
        pNode->m_pData = pNewInfo;
        pNewInfo->m_pListNode = pNode;
        m_lstCache.MoveNodeToFront(pNode);
    }

    CharInfo* pInfo = NULL;
    CharInfoMap::iterator it = m_mapChars.find(cPair);
    if (it != m_mapChars.end())
        pInfo = &it->second;
    return pInfo;
}

int CFontCache::IsCharInCache(const CharPair& cPair)
{
    CharInfoMap::iterator it = m_mapChars.find(cPair);
    if (it == m_mapChars.end())
    {
        return FALSE;
    }
    return it->second.m_nCacheState == 0;
}

// PC 0x00647060
int CFontCache::PreloadChars(wchar_t* sChars, const CMetaFont* pMetaFont)
{
    int bLoading = FALSE;
    wchar_t* pChar;
    for (pChar = sChars; *pChar != 0; pChar++)
    {
        CharPair cPair;
        cPair.m_nFontID = pMetaFont->GetFontID(*pChar);
        cPair.m_wChar = *pChar;
        CharInfo* pInfo = GetChar(cPair);
        if (pInfo == NULL)
        {
            PutInCache(cPair);
            bLoading = TRUE;
        }
        else if (pInfo->m_nCacheState == FONTCACHE_CHAR_NOT_LOADED)
        {
            bLoading = TRUE;
        }
    }
    return bLoading;
}

// PC 0x00642FC0
unsigned char CMetaFont::GetFontID(wchar_t wChar) const
{
    if (!IsEaChar(wChar))
        return m_nFontID;
    return m_nEaFontID;
}

CMetaFont::CMetaFont(const CMetaFont& cMetaFont)
{
    m_nFlags = cMetaFont.m_nFlags;
    m_nEaFontID = cMetaFont.m_nEaFontID;
    m_nFontID = cMetaFont.m_nFontID;
    m_nID = cMetaFont.m_nID;
    m_fScale = cMetaFont.m_fScale;
    m_fEaScale = cMetaFont.m_fEaScale;
}

CMetaFont& CMetaFont::operator=(const CMetaFont& cMetaFont)
{
    m_nID = cMetaFont.m_nID;
    m_nFontID = cMetaFont.m_nFontID;
    m_nEaFontID = cMetaFont.m_nEaFontID;
    m_nFlags = cMetaFont.m_nFlags;
    m_fScale = cMetaFont.m_fScale;
    m_fEaScale = cMetaFont.m_fEaScale;
    return *this;
}

CMetaFont::CMetaFont(unsigned char nID, unsigned char nFontID, unsigned char nEaFontID, unsigned char nFlags, float fScale, float fEaScale)
{
    m_nID = nID;
    m_nFontID = nFontID;
    m_nEaFontID = nEaFontID;
    m_nFlags = nFlags;
    m_fScale = fScale;
    m_fEaScale = fEaScale;
}

CMetaFont::~CMetaFont()
{
}

// PC 0x00642A90
int CMetaFont::IsEaChar(wchar_t wChar) const
{
    return wChar >= FONTCACHE_EA_CHAR_FIRST;
}

// PC 0x00643C50
float CMetaFont::GetHeight() const
{
    FontInfo* pEaInfo = MetaFontCollection::GetFontInfo(m_nEaFontID);
    FontInfo* pInfo = MetaFontCollection::GetFontInfo(m_nFontID);
    if (pEaInfo == NULL || pInfo == NULL)
        return 0.0f;

    float fEaHeight = pEaInfo->m_nHeight * m_fEaScale;
    float fHeight = pInfo->m_nHeight * m_fScale;
    return (fEaHeight >= fHeight) ? fEaHeight : fHeight;
}

int MetaFontCollection::GetFontHeight(const CharPair& cPair)
{
    FontInfo* pInfo = GetFontInfo(cPair.m_nFontID);
    if (pInfo == NULL)
    {
        return 0;
    }
    return pInfo->m_nHeight;
}

// PC 0x00646930
unsigned char MetaFontCollection::RegisterFont(char* sFontInfoFile, char* sBitmapFile, unsigned char nHeight)
{
    if (ms_pmapRegisteredFonts == NULL)
    {
        ms_pmapRegisteredFonts = new RegisteredFontMap();
    }

    if (ms_iFontRegistered > FONTCACHE_MAX_FONTS)
    {
        return (unsigned char)ms_pmapRegisteredFonts->begin()->first;
    }

    RegisteredFontMap::iterator it = ms_pmapRegisteredFonts->begin();
    while (it != ms_pmapRegisteredFonts->end())
    {
        if (strcmp(it->second.m_szFontInfoFile, sFontInfoFile) == 0)
        {
            return (unsigned char)it->first;
        }
        it++;
    }

    char* sNewFontInfoFile = (char*)malloc(strlen(sFontInfoFile) + 1);
    char* sNewBitmapFile = (char*)malloc(strlen(sBitmapFile) + 1);
    strcpy(sNewFontInfoFile, sFontInfoFile);
    strcpy(sNewBitmapFile, sBitmapFile);

    FontInfo cInfo;
    cInfo.m_szFontInfoFile = sNewFontInfoFile;
    cInfo.m_szBitmapFile = sNewBitmapFile;
    cInfo.m_nHeight = nHeight;
    ms_pmapRegisteredFonts->insert(RegisteredFontMap::value_type(ms_iFontRegistered, cInfo));
    return (unsigned char)ms_iFontRegistered++;
}

// PC 0x00646B40
void MetaFontCollection::UnRegisterFont(unsigned char nFontID)
{
    if (ms_pmapRegisteredFonts == NULL)
        return;

    RegisteredFontMap::iterator it = ms_pmapRegisteredFonts->find(nFontID);
    if (ms_pmapRegisteredFonts->end() != it)
    {
        FontInfo cInfo = it->second;
        free(cInfo.m_szFontInfoFile);
        free(cInfo.m_szBitmapFile);
        ms_pmapRegisteredFonts->erase(nFontID);
    }
    if (ms_pmapRegisteredFonts->size() == 0)
    {
        delete ms_pmapRegisteredFonts;
        ms_pmapRegisteredFonts = NULL;
    }
}

char* MetaFontCollection::GetFontInfoLocation(const CharPair& cPair)
{
    if (ms_pmapRegisteredFonts != NULL)
    {
        RegisteredFontMap::iterator it = ms_pmapRegisteredFonts->find(cPair.m_nFontID);
        if (it != ms_pmapRegisteredFonts->end())
            return it->second.m_szFontInfoFile;
    }
    return NULL;
}

char* MetaFontCollection::GetFontBitmapLocation(const CharPair& cPair)
{
    if (ms_pmapRegisteredFonts != NULL)
    {
        RegisteredFontMap::iterator it = ms_pmapRegisteredFonts->find(cPair.m_nFontID);
        if (it != ms_pmapRegisteredFonts->end())
            return it->second.m_szBitmapFile;
    }
    return NULL;
}

// PC 0x00642AA0
char* NextLine(char* pText)
{
    char* pLine = strchr(pText, '\n');
    if (pLine == NULL)
    {
        return NULL;
    }
    pLine++;
    while (*pLine == '\t' || *pLine == '\n' || *pLine == ' ' || *pLine == '\r' || *pLine < 0)
    {
        pLine++;
    }
    return pLine;
}

// PC 0x00642AE0
CExoString FixFontFileSpecifier(const char* sFileName)
{
    char sXboxFonts[] = "d:\\fonts\\";
    CExoString sFile(sFileName);
    sFile = sFile.LowerCase();
    int nPosition;
    {
        CExoString sPrefix(sXboxFonts);
        nPosition = sFile.Find(sPrefix);
    }
    if (nPosition == 0)
    {
        sFile = sFile.SubString(9, -1);
        sFile = CExoString("HD0:fonts\\") + sFile;
    }
    sFile = g_pExoBase->GetExoAliasList()->ResolveFileName(sFile, 0xFFFF, TRUE);
    return sFile;
}

static void FontFileError(const char* sFileName)
{
}

// PC 0x00647140
int MetaFontCollection::Init(char* sFileName, int nMetaFontID)
{
    HANDLE hFile = CreateFileA(sFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_RANDOM_ACCESS, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return E_FAIL;

    if (ms_pmapMetaFont == NULL)
    {
        ms_pmapMetaFont = new MetaFontMap();
    }

    DWORD nFileSizeHigh;
    DWORD nFileSize = GetFileSize(hFile, &nFileSizeHigh);
    char* pFileData = (char*)malloc(nFileSize + 1);
    memset(pFileData, 0, nFileSize + 1);
    DWORD nBytesRead;
    if (!ReadFile(hFile, pFileData, nFileSize, &nBytesRead, NULL))
    {
        free(pFileData);
        CloseHandle(hFile);
        return E_FAIL;
    }

    char* pText = pFileData;
    while (pText != NULL && *pText != '\0')
    {
        if (*pText == ';')
        {
            pText = NextLine(pText);
        }

        float fScale = 1.0f;
        float fFontScale = 1.0f;
        float fEaFontScale = 1.0f;
        unsigned char nFontID;
        unsigned char nEaFontID;
        char sFontKey[20];
        char sBitmapKey[20];
        char sFontInfoFile[256];
        char sBitmapFile[256];

        char* pLine = NextLine(pText);
        if (pLine == NULL)
        {
            SetLastError(ERROR_INVALID_DATA);
            return E_FAIL;
        }
        for (int nFont = 0; nFont < 2; nFont++)
        {
            if (sscanf(pLine, "%20[a-z]=%256[!-z]{%f}", sFontKey, sFontInfoFile, &fScale) < 2)
            {
                SetLastError(ERROR_INVALID_DATA);
                return E_FAIL;
            }
            pLine = NextLine(pLine);
            if (pLine == NULL)
            {
                SetLastError(ERROR_INVALID_DATA);
                return E_FAIL;
            }
            if (sscanf(pLine, "%20[a-z]=%256s", sBitmapKey, sBitmapFile) < 2)
            {
                SetLastError(ERROR_INVALID_DATA);
                return E_FAIL;
            }
            pLine = NextLine(pLine);
            if (pLine == NULL)
            {
                SetLastError(ERROR_INVALID_DATA);
                return E_FAIL;
            }

            CExoString sFontFile = FixFontFileSpecifier(sFontInfoFile);
            CExoString sBitmap = FixFontFileSpecifier(sBitmapFile);
            HANDLE hFont = CreateFileA(sFontFile.CStr(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                       FILE_FLAG_RANDOM_ACCESS, NULL);
            if (hFont != INVALID_HANDLE_VALUE)
            {
                unsigned char nHeight;
                DWORD nHeightRead;
                if (ReadFile(hFont, &nHeight, 1, &nHeightRead, NULL))
                {
                    if (nFont == 0)
                    {
                        nFontID = RegisterFont(sFontInfoFile, sBitmapFile, nHeight);
                        fFontScale = fScale;
                    }
                    else if (nFont == 1)
                    {
                        nEaFontID = RegisterFont(sFontInfoFile, sBitmapFile, nHeight);
                        fEaFontScale = fScale;
                    }
                }
                else
                {
                    SetLastError(ERROR_INVALID_DATA);
                    FontFileError(sFontFile.CStr());
                }
                CloseHandle(hFont);
            }
            else
            {
                FontFileError(sFontFile.CStr());
            }
        }

        long nFlags;
        sscanf(pLine, "%256[a-z]=%ld", sFontInfoFile, &nFlags);
        pText = NextLine(pLine);

        ms_pmapMetaFont->insert(MetaFontMap::value_type((unsigned char)nMetaFontID, CMetaFont((unsigned char)nMetaFontID, nFontID, nEaFontID, (unsigned char)nFlags, fFontScale, fEaFontScale)));
    }

    free(pFileData);
    CloseHandle(hFile);
    return S_OK;
}

// PC 0x00647550
int MetaFontCollection::Close()
{
    for (int nFont = 0; nFont < ms_iFontRegistered; nFont++)
    {
        UnRegisterFont((unsigned char)nFont);
    }
    ms_iFontRegistered = 0;
    if (ms_pmapMetaFont != NULL)
    {
        delete ms_pmapMetaFont;
        ms_pmapMetaFont = NULL;
    }
    return 0;
}

// PC 0x00643A10
FontInfo* MetaFontCollection::GetFontInfo(unsigned char nFontID)
{
    if (ms_pmapRegisteredFonts != NULL)
    {
        RegisteredFontMap::iterator it = ms_pmapRegisteredFonts->find(nFontID);
        if (it != ms_pmapRegisteredFonts->end())
            return &it->second;
    }
    return NULL;
}

// PC 0x00643A50
CMetaFont* MetaFontCollection::GetMetaFont(unsigned char nMetaFontID)
{
    if (ms_pmapMetaFont == NULL)
        return NULL;
    MetaFontMap::iterator it = ms_pmapMetaFont->find(nMetaFontID);
    if (it == ms_pmapMetaFont->end())
        return NULL;
    else
        return &it->second;
}

// PC 0x00646270
VOID CALLBACK fnIOComplete(DWORD dwErrorCode, DWORD dwNumberOfBytesTransfered, LPOVERLAPPED lpOverlapped)
{
    Callback* pCallback = (Callback*)lpOverlapped->hEvent;
    pCallback->DoCallBack();
    free(lpOverlapped);
}

// PC 0x00646C10
void CResourceLoader::ProcessRequests()
{
    if (m_pResourceMap == NULL || m_pResourceMap->size() == 0)
        return;

    ResourceMap::iterator it = m_pResourceMap->begin();
    while (m_pResourceMap->end() != it)
    {
        if (CFontCache::m_iOutstandingResourceRequests >= m_iMaxLoad)
            break;

        if (it->m_pCallback->m_nState == 0)
        {
            Game_ResourceLoad(MetaFontCollection::GetFontInfoLocation(it->m_pCallback->m_cPair), it->m_pCallback->m_pFontInfoData,
                              it->m_nSize, it->m_nOffset, it->m_pCallback);
        }
        else
        {
            Game_ResourceLoad(MetaFontCollection::GetFontBitmapLocation(it->m_pCallback->m_cPair), it->m_pCallback->m_pBitmapData,
                              it->m_nSize, it->m_nOffset, it->m_pCallback);
        }
        m_pResourceMap->erase(it++);
    }
}

// PC 0x00647650
void CResourceLoader::ResourceQueueClose()
{
    if (m_pResourceMap != NULL)
    {
        ResourceMap::iterator it = m_pResourceMap->begin();
        while (it != m_pResourceMap->end())
        {
            free(it->m_pCallback);
            it++;
        }
        m_pResourceMap->clear();
        delete m_pResourceMap;
        m_pResourceMap = NULL;
    }
}

// PC 0x006475B0
void CResourceLoader::ResourceQueueInit()
{
    if (m_pResourceMap == NULL)
    {
        m_pResourceMap = new ResourceMap();
    }
}

// PC 0x006462D0
int Game_ResourceLoad(const char* sFileName, unsigned char*& pBuffer, unsigned long nSize, unsigned long nOffset,
                      Callback* pCallback)
{
    unsigned int nReadSize = nSize;
    if (nSize < g_dwSectorSize)
    {
        nReadSize = g_dwSectorSize;
    }
    else if (nSize % g_dwSectorSize != 0)
    {
        nReadSize = g_dwSectorSize * (nSize / g_dwSectorSize);
    }

    if (pCallback->m_nState == 0)
        pCallback->m_nFontInfoOffset = nOffset % g_dwSectorSize;
    else
        pCallback->m_nBitmapOffset = nOffset % g_dwSectorSize;

    pBuffer = (unsigned char*)malloc(nReadSize);

    int bOpened = FALSE;
    HANDLE hFile;
    FileHandleMap::iterator it = g_mapFileNameHandle.find(sFileName);
    if (it == g_mapFileNameHandle.end())
    {
        CExoString sFile = FixFontFileSpecifier(sFileName);
        hFile = CreateFileA(sFile.CStr(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                            FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            FontFileError(sFile.CStr());
        }
        bOpened = TRUE;
    }
    else
    {
        hFile = it->second;
    }

    OVERLAPPED* pOverlapped = (OVERLAPPED*)malloc(sizeof(OVERLAPPED));
    pOverlapped->hEvent = pCallback;
    pOverlapped->Offset = g_dwSectorSize * (nOffset / g_dwSectorSize);
    pOverlapped->OffsetHigh = 0;
    pOverlapped->Internal = 0;
    pOverlapped->InternalHigh = 0;

    int nResult = ReadFileEx(hFile, pBuffer, nReadSize, pOverlapped, fnIOComplete);
    if (nResult != 1)
    {
        nResult = GetLastError();
    }
    else
    {
        CFontCache::m_iOutstandingResourceRequests++;
    }
    if (bOpened == TRUE)
    {
        return CloseHandle(hFile);
    }
    return nResult;
}

// PC 0x00642CA0
VOID CALLBACK IODone(DWORD dwErrorCode, DWORD dwNumberOfBytesTransfered, LPOVERLAPPED lpOverlapped)
{
    lpOverlapped->hEvent = (HANDLE)1;
}

// PC 0x00645C00
void OptimizeFileAccessByKeepingFileHandle()
{
    g_mapFileNameHandle.clear();

    unsigned char nFont = 0;
    FontInfo* pInfo = MetaFontCollection::GetFontInfo(0);
    while (pInfo != NULL)
    {
        CExoString sFile = FixFontFileSpecifier(pInfo->m_szFontInfoFile);
        HANDLE hFile = CreateFileA(sFile.CStr(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                   FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING, NULL);
        if (hFile != INVALID_HANDLE_VALUE)
        {
            DWORD nFileSize = GetFileSize(hFile, NULL);
            char sDrive[4];
            strncpy(sDrive, pInfo->m_szFontInfoFile, 3);
            sDrive[3] = '\0';
            void* pSector = malloc(FONTCACHE_SECTOR_SIZE);
            OVERLAPPED cOverlapped;
            cOverlapped.hEvent = NULL;
            cOverlapped.Internal = 0;
            cOverlapped.InternalHigh = 0;
            cOverlapped.Offset = ((nFileSize - 1) / FONTCACHE_SECTOR_SIZE) * FONTCACHE_SECTOR_SIZE;
            cOverlapped.OffsetHigh = 0;
            BOOL bRead = ReadFileEx(hFile, pSector, FONTCACHE_SECTOR_SIZE, &cOverlapped, IODone);
            if (bRead == FALSE)
            {
                GetLastError();
            }
            else
            {
                while (cOverlapped.hEvent == NULL)
                {
                    SleepEx(1000, TRUE);
                }
            }
            free(pSector);
            g_mapFileNameHandle.insert(FileHandleMap::value_type(pInfo->m_szFontInfoFile, hFile));
        }
        else
        {
            FontFileError(sFile.CStr());
        }

        sFile = FixFontFileSpecifier(pInfo->m_szBitmapFile);
        hFile = CreateFileA(sFile.CStr(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                            FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING, NULL);
        if (hFile != INVALID_HANDLE_VALUE)
        {
            DWORD nFileSize = GetFileSize(hFile, NULL);
            char sDrive[4];
            strncpy(sDrive, pInfo->m_szBitmapFile, 3);
            sDrive[3] = '\0';
            void* pSector = malloc(FONTCACHE_SECTOR_SIZE);
            OVERLAPPED cOverlapped;
            cOverlapped.hEvent = NULL;
            cOverlapped.Internal = 0;
            cOverlapped.InternalHigh = 0;
            cOverlapped.Offset = ((nFileSize - 1) / FONTCACHE_SECTOR_SIZE) * FONTCACHE_SECTOR_SIZE;
            cOverlapped.OffsetHigh = 0;
            BOOL bRead = ReadFileEx(hFile, pSector, FONTCACHE_SECTOR_SIZE, &cOverlapped, IODone);
            if (bRead == FALSE)
            {
                GetLastError();
            }
            else
            {
                while (cOverlapped.hEvent == NULL)
                {
                    SleepEx(1000, TRUE);
                }
            }
            free(pSector);
            g_mapFileNameHandle.insert(FileHandleMap::value_type(pInfo->m_szBitmapFile, hFile));
        }
        else
        {
            FontFileError(sFile.CStr());
        }

        nFont++;
        pInfo = MetaFontCollection::GetFontInfo(nFont);
    }
}

// PC 0x00643D10
void CloseOpenFileHandles()
{
    if (g_mapFileNameHandle.size() != 0)
    {
        FileHandleMap::iterator it = g_mapFileNameHandle.begin();
        while (g_mapFileNameHandle.end() != it)
        {
            CloseHandle(it->second);
            it++;
        }
        g_mapFileNameHandle.clear();
    }
}


