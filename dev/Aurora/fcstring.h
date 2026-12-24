#ifndef FCSTRING_H
#define FCSTRING_H

struct IDirect3DDevice9;

#define FCSTRING_SAVED_STATES 18

class CFCStringBase
{
public:
    static void SetRenderStates(IDirect3DDevice9* pDevice, BOOL bAlphaBlend);
    static void RestoreRenderStates(IDirect3DDevice9* pDevice);

    static unsigned long ms_adwSavedState[FCSTRING_SAVED_STATES];
};

#endif
