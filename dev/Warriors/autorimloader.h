#ifndef _AUTORIMLOADER_H_
#define _AUTORIMLOADER_H_

class CAutoRimLoader;

///////////////////////////////////////////////////////////////////////////////
//  CAutoFullscreenGuiRimLoader
//
//  Keeps the in-game menu resources loaded while a full screen panel is up.
///////////////////////////////////////////////////////////////////////////////

class CAutoFullscreenGuiRimLoader
{
public:
    CAutoFullscreenGuiRimLoader(int nFlags);
    ~CAutoFullscreenGuiRimLoader();

    void CompleteLoad();

    CAutoRimLoader* m_pRimLoader;           // +0
};

#endif
