#ifndef FCSTRING_H
#define FCSTRING_H

#include <windows.h>
#include <d3dx9.h>
#include <list>
#include "fontcache.h"

struct IDirect3DDevice9;
class CFCStringBase;

#define FCSTRING_SAVED_STATES 18

//
class CFCStringList : public std::list<CFCStringBase*, Game_Allocator<CFCStringBase*> >
{
public:
    void* operator new(size_t nSize)
    {
        return malloc(nSize);
    }

    void operator delete(void* pMemory)
    {
        free(pMemory);
    }
};

class CFCStringBase
{
public:
    void* operator new(size_t nSize)
    {
        return malloc(nSize);
    }

    void operator delete(void* pMemory)
    {
        free(pMemory);
    }

    CFCStringBase(CFontCache* pFontCache, unsigned long nWidth, unsigned long nHeight, BOOL bCopyText);
    virtual ~CFCStringBase();
    virtual void Set(const CMetaFont* pMetaFont, wchar_t* sText, unsigned long nColor, RECT* pRect, RECT* pClipRect);
    virtual void SetScale(float fScale);
    virtual void RenderThis(IDirect3DDevice9* pDevice);
    virtual void Render(IDirect3DDevice9* pDevice);

    static CFCStringBase* CreateInstance(CFontCache* pFontCache, unsigned long nWidth, unsigned long nHeight, BOOL bCopyText);
    static void DestroyInstance(CFCStringBase* pString);
    static void ClearList();
    static void RenderAll(IDirect3DDevice9* pDevice);
    static void SetRenderStates(IDirect3DDevice9* pDevice, BOOL bSaveStates);
    static void RestoreRenderStates(IDirect3DDevice9* pDevice);
    void Move(RECT* pRect, RECT* pClipRect);
    void UpdateString(const wchar_t* sNewText);
    void Show();
    void Hide();
    bool ForceStringLoad();
    int HowWideForLines(int nLines);
    int HowManyLinesForWidth(int nWidth);

    static CFCStringList* ms_plstString;
    static DWORD ms_adwSavedState[FCSTRING_SAVED_STATES];
    static class CAurTexture* m_pPreviousTexture;

    CFontCache* m_pFontCache;               // +4
    BOOL m_bLoaded;                         // +8
    wchar_t* m_sText;                       // +12
    unsigned long m_nColor;                 // +16
    const CMetaFont* m_pMetaFont;           // +20
    RECT m_cRect;                           // +24
    unsigned long m_nWidth;                 // +40
    unsigned long m_nHeight;                // +44
    RECT m_cClipRect;                       // +48
    BOOL m_bCopyText;                       // +64
    float m_fScale;                         // +68
    D3DXMATRIX m_mScale;                    // +72
    D3DXMATRIX m_mWorld;                    // +136
    D3DXMATRIX m_mRotation;                 // +200
    D3DXMATRIX m_mFlip;                     // +264
    D3DXMATRIX m_mTranslation;              // +328
    int m_nNumVertices;                     // +392
    int m_pVertexBuffer;                    // +396
    int m_nVertexBufferSize;                // +400
    BOOL m_bVisible;                        // +404
    int m_nPage;                            // +408
    BOOL m_bUpdate;                         // +412
};

#endif
