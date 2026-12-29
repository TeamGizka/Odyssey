#ifndef FONTCACHE_H
#define FONTCACHE_H

#include <stdlib.h>
#include <new>
#include <map>
#include <set>
#include <hash_map>

struct IDirect3DDevice9;
struct IDirect3DTexture9;
class CExoString;

#define FONTCACHE_SECTOR_SIZE 1024
#define FONTCACHE_EA_CHAR_FIRST 0x3000
#define FONTCACHE_CHAR_NOT_LOADED 0xFF
#define FONTCACHE_MAX_FONTS 255

template <class T>
class Game_Allocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef T& reference;
    typedef const T* const_pointer;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef Game_Allocator<U> other;
    };

    Game_Allocator() {}
    Game_Allocator(const Game_Allocator<T>&) {}
    template <class U>
    Game_Allocator(const Game_Allocator<U>&) {}
    template <class U>
    Game_Allocator<T>& operator=(const Game_Allocator<U>&) { return *this; }

    pointer address(reference x) const { return &x; }
    const_pointer address(const_reference x) const { return &x; }
    pointer allocate(size_type nCount)
    {
        pointer p = (pointer)malloc(nCount * sizeof(T));
        return p;
    }
    pointer allocate(size_type nCount, const void*) { return allocate(nCount); }
    void deallocate(pointer p, size_type) { free(p); }
    void construct(pointer p, const T& val) { *p = val; }
    void destroy(pointer p) { p->~T(); }
    size_type max_size() const
    {
        size_type nCount = (size_type)(-1) / sizeof(T);
        return (0 < nCount ? nCount : 1);
    }
};

template <class T, class U>
inline bool operator==(const Game_Allocator<T>&, const Game_Allocator<U>&) { return true; }
template <class T, class U>
inline bool operator!=(const Game_Allocator<T>&, const Game_Allocator<U>&) { return false; }

class Game_Object
{
public:
    void* operator new(size_t nSize)
    {
        return malloc(nSize);
    }

    // PC 0x006429F0
    void operator delete(void* pMemory)
    {
        free(pMemory);
    }
};

struct CharPair
{
    wchar_t m_wChar;
    unsigned char m_nFontID;
};

struct CompareCharPair : public stdext::hash_compare<CharPair>
{
    size_t operator()(const CharPair& cPair) const
    {
        return cPair.m_wChar + (cPair.m_nFontID << 16);
    }

    bool operator()(const CharPair& cFirst, const CharPair& cSecond) const
    {
        return cFirst.m_nFontID < cSecond.m_nFontID ||
               (cFirst.m_nFontID <= cSecond.m_nFontID && cFirst.m_wChar < cSecond.m_wChar);
    }
};

struct ListNode;

struct CharInfo
{
    unsigned char m_nCacheState;
    CharPair m_cPair;
    unsigned short m_nY;
    unsigned short m_nX;
    char m_nABCWidthA;
    char m_nABCWidthB;
    char m_nABCWidthC;
    ListNode* m_pListNode;
    unsigned int m_nBitmapOffset;
    int m_nReserved24;
    unsigned char m_nPage;
};

struct ListNode
{
    ListNode* m_pPrev;
    ListNode* m_pNext;
    CharInfo* m_pData;
};

class CList
{
public:
    void InsertNode(ListNode*);
    void MoveNodeToBack(ListNode*);
    CList()
    {
        m_pTail = NULL;
        m_pHead = NULL;
    }

    ~CList()
    {
        Clear();
    }

    // PC 0x00642A00
    void Clear()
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

    // PC 0x00642A40
    void MoveNodeToFront(ListNode* pNode)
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

    ListNode* m_pHead;
    ListNode* m_pTail;
};

class CMetaFont
{
public:
    CMetaFont(unsigned char nID, unsigned char nFontID, unsigned char nEaFontID, unsigned char nFlags, float fScale, float fEaScale)
    {
        m_nID = nID;
        m_nFontID = nFontID;
        m_nEaFontID = nEaFontID;
        m_nFlags = nFlags;
        m_fScale = fScale;
        m_fEaScale = fEaScale;
    }
    CMetaFont(const CMetaFont& cMetaFont)
    {
        m_nFlags = cMetaFont.m_nFlags;
        m_nEaFontID = cMetaFont.m_nEaFontID;
        m_nFontID = cMetaFont.m_nFontID;
        m_nID = cMetaFont.m_nID;
        m_fScale = cMetaFont.m_fScale;
        m_fEaScale = cMetaFont.m_fEaScale;
    }
    ~CMetaFont() {}
    CMetaFont& operator=(const CMetaFont& cMetaFont)
    {
        m_nID = cMetaFont.m_nID;
        m_nFontID = cMetaFont.m_nFontID;
        m_nEaFontID = cMetaFont.m_nEaFontID;
        m_nFlags = cMetaFont.m_nFlags;
        m_fScale = cMetaFont.m_fScale;
        m_fEaScale = cMetaFont.m_fEaScale;
        return *this;
    }

    int IsEaChar(wchar_t wChar) const;
    unsigned char GetFontID(wchar_t wChar) const;

    float GetHeight() const;

    unsigned char m_nID;
    unsigned char m_nFontID;
    unsigned char m_nEaFontID;
    unsigned char m_nFlags;
    float m_fScale;
    float m_fEaScale;
};

struct FontInfo
{
    char* m_szFontInfoFile;
    char* m_szBitmapFile;
    unsigned char m_nHeight;
    int m_nReserved;
};

struct CompareBytes
{
    bool operator()(unsigned char nFirst, unsigned char nSecond) const
    {
        return nFirst < nSecond;
    }
};

class MetaFontMap : public Game_Object, public std::map<unsigned char, CMetaFont, CompareBytes, Game_Allocator<std::pair<const unsigned char, CMetaFont> > >
{
};

class RegisteredFontMap : public Game_Object, public std::map<int, FontInfo, std::less<int>, Game_Allocator<std::pair<const int, FontInfo> > >
{
};

class MetaFontCollection
{
public:
    static int Init(char* sFileName, int nMetaFontID);
    static int Close();
    static unsigned char RegisterFont(char* sFontInfoFile, char* sBitmapFile, unsigned char nHeight);
    static void UnRegisterFont(unsigned char nFontID);
    static FontInfo* GetFontInfo(unsigned char nFontID);
    static CMetaFont* GetMetaFont(unsigned char nMetaFontID);
    int GetFontHeight(const CharPair&);

    static char* GetFontInfoLocation(const CharPair& cPair)
    {
        if (ms_pmapRegisteredFonts != NULL)
        {
            RegisteredFontMap::iterator it = ms_pmapRegisteredFonts->find(cPair.m_nFontID);
            if (it != ms_pmapRegisteredFonts->end())
                return it->second.m_szFontInfoFile;
        }
        return NULL;
    }

    static char* GetFontBitmapLocation(const CharPair& cPair)
    {
        if (ms_pmapRegisteredFonts != NULL)
        {
            RegisteredFontMap::iterator it = ms_pmapRegisteredFonts->find(cPair.m_nFontID);
            if (it != ms_pmapRegisteredFonts->end())
                return it->second.m_szBitmapFile;
        }
        return NULL;
    }

    static MetaFontMap* ms_pmapMetaFont;
    static RegisteredFontMap* ms_pmapRegisteredFonts;
    static int ms_iFontRegistered;
};

typedef stdext::hash_map<CharPair, CharInfo, CompareCharPair, Game_Allocator<std::pair<const CharPair, CharInfo> > > CharInfoMap;

class CFontCache : public Game_Object
{
public:
    CFontCache(unsigned long nWidth, unsigned long nHeight, unsigned long nDepth, IDirect3DDevice9* pDevice,
               unsigned long nCellWidth, unsigned long nCellHeight);
    ~CFontCache();

    static CFontCache* CreateInstance(unsigned long nWidth, unsigned long nHeight, unsigned long nDepth,
                                      IDirect3DDevice9* pDevice, unsigned long nCellWidth, unsigned long nCellHeight);
    void Release();

    void ClearCache();
    CharInfo* GetChar(const CharPair& cPair);
    CharInfo* PutInCache(const CharPair& cPair);
    int PreloadChars(wchar_t* sChars, const CMetaFont* pMetaFont);
    void AddRef();
    int FindFontInfoOffset(const CharPair&);
    int IsCharInCache(const CharPair&);
    void MoveCharToBack(CharPair&);

    unsigned int m_nWidth;
    unsigned int m_nHeight;
    unsigned int m_nDepth;
    IDirect3DDevice9* m_pDevice;
    IDirect3DTexture9* m_pTexture;
    unsigned int m_nCellWidth;
    unsigned int m_nCellHeight;
    unsigned int m_nUsedCells;
    CList m_lstCache;
    unsigned int m_nMaxCells;
    CharInfoMap m_mapChars;
    int m_nRefCount;
    unsigned int m_nCellsPerRow;

    static int m_iOutstandingResourceRequests;
};

class Callback
{
public:
    void DoCallBack()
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

    void CallbackBitmap();
    int CallbackFontInfo();

    unsigned char* m_pFontInfoData;
    unsigned char* m_pBitmapData;
    unsigned int m_nFontInfoSize;
    unsigned int m_nBitmapSize;
    unsigned int m_nFontInfoOffset;
    unsigned int m_nBitmapOffset;
    CharPair m_cPair;
    CFontCache* m_pFontCache;
    int m_nState;
    unsigned char m_nChannel;
};

struct Resource
{
    unsigned int m_nOffset;
    unsigned int m_nSize;
    Callback* m_pCallback;
};

struct ResComp
{
    bool operator()(const Resource& cFirst, const Resource& cSecond) const
    {
        if (cFirst.m_pCallback != NULL && cSecond.m_pCallback != NULL)
        {
            const CharPair& cPairA = cFirst.m_pCallback->m_cPair;
            const CharPair& cPairB = cSecond.m_pCallback->m_cPair;
            if (cPairA.m_nFontID < cPairB.m_nFontID)
            {
                return true;
            }
            if (cPairA.m_nFontID > cPairB.m_nFontID)
            {
                return false;
            }
            if (cPairA.m_wChar < cPairB.m_wChar)
            {
                return true;
            }
        }
        return false;
    }
};

class ResourceMap : public Game_Object, public std::multiset<Resource, ResComp, Game_Allocator<Resource> >
{
};

class CResourceLoader
{
public:
    static void ResourceQueueInit();
    static void ResourceQueueClose();
    static void ProcessRequests();
    void ResourceRequest(unsigned long, unsigned long, Callback*);

    static ResourceMap* m_pResourceMap;
    static int m_iMaxLoad;
};

CExoString FixFontFileSpecifier(const char* sFileName);
void CloseOpenFileHandles();
void OptimizeFileAccessByKeepingFileHandle();
int Game_ResourceLoad(const char* sFileName, unsigned char*& pBuffer, unsigned long nSize, unsigned long nOffset,
                      Callback* pCallback);
void DisplayPackedFontTextIfReady(IDirect3DDevice9* pDevice, CFontCache* pFontCache,
                                  const CMetaFont* pMetaFont, wchar_t* sText, unsigned int nColor,
                                  float fX, float fY, float fScaleX, float fScaleY);
bool WordWrap_CanBreakLineAt(const wchar_t* pChar, const wchar_t* pLineStart);
const wchar_t* WordWrap_FindNonWhiteSpaceForward(const wchar_t* pText);
const wchar_t* FindNonWhiteSpaceBackward(const wchar_t* pText, const wchar_t* pLineStart);
#endif
