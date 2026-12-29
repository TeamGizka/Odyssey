#ifndef FCSTRING_H
#define FCSTRING_H

struct IDirect3DDevice9;

#define FCSTRING_SAVED_STATES 18

class CFCStringBase
{
public:
    static void SetRenderStates(IDirect3DDevice9* pDevice, BOOL bAlphaBlend);
    static void RestoreRenderStates(IDirect3DDevice9* pDevice);
    void ClearList();
    void DestroyInstance(CFCStringBase*);
    int ForceStringLoad();
    void Hide();
    int HowManyLinesForWidth(int);
    int HowWideForLines(int);
    void Move(RECT*, RECT*);
    void RenderAll(IDirect3DDevice9*);
    void Show();
    void UpdateString(const wchar_t*);

    static CFCStringBase* ms_plstString;
    static unsigned long ms_adwSavedState[FCSTRING_SAVED_STATES];
    static class CAurTexture* m_pPreviousTexture;
};

#endif
