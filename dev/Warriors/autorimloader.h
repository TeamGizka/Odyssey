#ifndef _AUTORIMLOADER_H_
#define _AUTORIMLOADER_H_

#include "exobase.h"

//
//
//
//
//
//

class CAutoRimLoader
{
public:
    CAutoRimLoader(CExoString sFileName, BOOL bBackgroundLoad);
    ~CAutoRimLoader();

    void CompleteLoad();

    BOOL m_bBackgroundLoad;                  // +0
    CExoString m_sFileName;                  // +4
};

class CAutoFullscreenGuiRimLoader
{
public:
    CAutoFullscreenGuiRimLoader(BOOL bBackgroundLoad);
    ~CAutoFullscreenGuiRimLoader();

    void CompleteLoad();
    void FreeFrameBufferTextures();

    CAutoRimLoader* m_pRimLoader;           // +0

    static int m_nRefCount;
    static int m_nOldFrameBuffer;
};

#endif
