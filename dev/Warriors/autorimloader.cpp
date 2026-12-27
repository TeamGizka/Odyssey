///////////////////////////////////////////////////////////////////////////////
//  autorimloader.cpp
//
//  Resource images that stay loaded as long as their loader exists.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurrenderdx.h"
#include "autorimloader.h"
#include "cappbase.h"
#include "ccampaign.h"

#define FULLSCREEN_GUI_RIM      "HD0:\\Data\\InGameMenu-a"

extern BOOL g_bBeginScene;
extern BOOL g_bDrawThisFrame;
extern int doframebuffer;

int CAutoFullscreenGuiRimLoader::m_nRefCount;
int CAutoFullscreenGuiRimLoader::m_nOldFrameBuffer;

// PC 0x004045D0
CAutoRimLoader::CAutoRimLoader(CExoString sFileName, BOOL bBackgroundLoad)
{
    m_bBackgroundLoad = bBackgroundLoad;
    m_sFileName = sFileName;
    g_pExoResMan->AddResourceImageFile(sFileName, bBackgroundLoad, FALSE, TRUE);
}

// PC 0x00404660
CAutoRimLoader::~CAutoRimLoader()
{
    g_pExoResMan->RemoveResourceImageFile(m_sFileName);
}

inline void CAutoRimLoader::CompleteLoad()
{
    if (m_bBackgroundLoad)
    {
        m_bBackgroundLoad = FALSE;
        g_pExoResMan->AddResourceImageFile(m_sFileName, FALSE, FALSE, TRUE);
    }
}

// PC 0x004046C0
void CAutoFullscreenGuiRimLoader::CompleteLoad()
{
    if (m_pRimLoader)
    {
        m_pRimLoader->CompleteLoad();
    }
}

// PC 0x004046F0
void CAutoFullscreenGuiRimLoader::FreeFrameBufferTextures()
{
    if (g_pAppBase && g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetCamera())
    {
        g_pAppBase->GetCampaign()->GetCamera()->FinishMultistageRender();
        if (g_bBeginScene)
        {
            D3DRender::EndScene(TRUE);
            g_bBeginScene = FALSE;
        }
        g_bDrawThisFrame = FALSE;
    }
    D3DRender::SetFrameBufferTexturesLoaded(false);
}

// PC 0x00404750
CAutoFullscreenGuiRimLoader::CAutoFullscreenGuiRimLoader(BOOL bBackgroundLoad)
{
    m_pRimLoader = NULL;
    if (m_nRefCount == 0)
    {
        m_nOldFrameBuffer = doframebuffer;
        doframebuffer = 0;
        FreeFrameBufferTextures();
    }
    m_nRefCount++;
    m_pRimLoader = new CAutoRimLoader(FULLSCREEN_GUI_RIM, bBackgroundLoad);
}

// PC 0x004047F0
CAutoFullscreenGuiRimLoader::~CAutoFullscreenGuiRimLoader()
{
    m_nRefCount--;
    if (m_nRefCount == 0)
    {
        doframebuffer = m_nOldFrameBuffer;
        AurDumpAllDelayFreedTextures();
        delete m_pRimLoader;
        D3DRender::SetFrameBufferTexturesLoaded(true);
        m_pRimLoader = NULL;
    }
    else
    {
        delete m_pRimLoader;
        m_pRimLoader = NULL;
    }
}
