///////////////////////////////////////////////////////////////////////////////
//  xbsavedgame.cpp
//
//  One saved game of the Xbox.
///////////////////////////////////////////////////////////////////////////////

#include "xbsavedgame.h"

CXBSavedGame::CXBSavedGame()
    : m_sName(),
      m_sDirectory(),
      m_pImage(NULL)
{
    Init();
}

void CXBSavedGame::Init()
{
    m_sName[0] = 0;
    m_sDirectory[0] = 0;
    m_nLastWriteTime = 0;
    m_hFind = INVALID_HANDLE_VALUE;
    if (m_pImage != NULL)
    {
        m_pImage->Release();
        m_pImage = NULL;
    }
    m_bHasImage = TRUE;
}

CXBSavedGame::CXBSavedGame(const CXBSavedGame& cGame)
    : m_sName(),
      m_sDirectory(),
      m_hFind(cGame.m_hFind),
      m_pImage(NULL),
      m_bHasImage(cGame.m_bHasImage),
      m_nLastWriteTime(cGame.m_nLastWriteTime)
{
    lstrcpyW(m_sName, cGame.m_sName);
    lstrcpyA(m_sDirectory, cGame.m_sDirectory);
    if (cGame.m_pImage != NULL)
    {
        m_pImage = cGame.m_pImage;
        m_pImage->AddRef();
    }
}

CXBSavedGame& CXBSavedGame::operator=(const CXBSavedGame& cGame)
{
    lstrcpyW(m_sName, cGame.m_sName);
    lstrcpyA(m_sDirectory, cGame.m_sDirectory);
    m_hFind = cGame.m_hFind;
    m_bHasImage = cGame.m_bHasImage;
    m_nLastWriteTime = cGame.m_nLastWriteTime;
    if (m_pImage != NULL)
    {
        m_pImage->Release();
        m_pImage = NULL;
    }
    if (cGame.m_pImage != NULL)
    {
        m_pImage = cGame.m_pImage;
        m_pImage->AddRef();
    }
    return *this;
}

CXBSavedGame::~CXBSavedGame()
{
    if (m_pImage != NULL)
    {
        m_pImage->Release();
        m_pImage = NULL;
    }
}

CXBSavedGame::CXBSavedGame(const XGAME_FIND_DATA& cFindData)
    : m_sName(),
      m_sDirectory(),
      m_hFind(INVALID_HANDLE_VALUE),
      m_pImage(NULL),
      m_bHasImage(TRUE),
      m_nLastWriteTime(*(unsigned __int64*)&cFindData.wfd.ftLastWriteTime)
{
    lstrcpynW(m_sName, cFindData.szSaveGameName, MAX_PATH);
    lstrcpynA(m_sDirectory, cFindData.szSaveGameDirectory, MAX_PATH);
}

CXBSavedGame::CXBSavedGame(const wchar_t* sName, const char* sDirectory)
    : m_sName(),
      m_sDirectory(),
      m_hFind(INVALID_HANDLE_VALUE),
      m_pImage(NULL),
      m_bHasImage(TRUE),
      m_nLastWriteTime(0)
{
    lstrcpynW(m_sName, sName, MAX_PATH);
    lstrcpynA(m_sDirectory, sDirectory, MAX_PATH);
}

BOOL CXBSavedGame::CreateGame(char cDrive, const wchar_t* sName)
{
    return FALSE;
}

BOOL CXBSavedGame::OpenGame(char cDrive, const wchar_t* sName, unsigned long nCreationDisposition)
{
    return FALSE;
}

BOOL CXBSavedGame::DeleteGame()
{
    return FALSE;
}

BOOL CXBSavedGame::IsEmpty() const
{
    return m_sName[0] == 0;
}

char CXBSavedGame::GetDrive() const
{
    return m_sDirectory[0];
}

unsigned long CXBSavedGame::GetSize() const
{
    return 0;
}

FILETIME CXBSavedGame::GetLastWriteTime() const
{
    FILETIME cTime = { 0, 0 };
    return cTime;
}

unsigned __int64 CXBSavedGame::GetLastWriteQword() const
{
    return 0;
}

const wchar_t* CXBSavedGame::GetName() const
{
    return m_sName;
}

const char* CXBSavedGame::GetDirectory() const
{
    return m_sDirectory;
}

BOOL CXBSavedGame::GetImage(IDirect3DTexture9** ppTexture) const
{
    return FALSE;
}

BOOL CXBSavedGame::SaveImage(IDirect3DTexture9* pTexture)
{
    return FALSE;
}
