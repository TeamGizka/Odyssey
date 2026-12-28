#ifndef _XBSAVEDGAME_H_
#define _XBSAVEDGAME_H_

#include "exobase.h"
#include "../Math3D/math3d.h"
#include <windows.h>
#include <d3d9.h>

///////////////////////////////////////////////////////////////////////////////
//  XGAME_FIND_DATA
//
//  What the search for saved games of the Xbox gives back.
///////////////////////////////////////////////////////////////////////////////

struct _XGAME_FIND_DATA
{
    WIN32_FIND_DATAA wfd;
    char szSaveGameDirectory[MAX_PATH];
    wchar_t szSaveGameName[MAX_PATH];
};

typedef _XGAME_FIND_DATA XGAME_FIND_DATA;

///////////////////////////////////////////////////////////////////////////////
//  CXBSavedGame
//
//  One saved game of the Xbox: its name, its directory and its picture.  The
//  calls of the console have no body on PC.
///////////////////////////////////////////////////////////////////////////////

class CXBSavedGame
{
public:
    CXBSavedGame();
    CXBSavedGame(const CXBSavedGame& cGame);
    CXBSavedGame(const XGAME_FIND_DATA& cFindData);
    CXBSavedGame(const wchar_t* sName, const char* sDirectory);
    ~CXBSavedGame();

    CXBSavedGame& operator=(const CXBSavedGame& cGame);

    void Init();

    BOOL CreateGame(char cDrive, const wchar_t* sName);
    BOOL OpenGame(char cDrive, const wchar_t* sName, unsigned long nCreationDisposition);
    BOOL DeleteGame();

    BOOL IsEmpty() const;
    char GetDrive() const;
    unsigned long GetSize() const;
    FILETIME GetLastWriteTime() const;
    unsigned __int64 GetLastWriteQword() const;
    const wchar_t* GetName() const;
    const char* GetDirectory() const;
    BOOL GetImage(IDirect3DTexture9** ppTexture) const;
    BOOL SaveImage(IDirect3DTexture9* pTexture);

private:
    wchar_t m_sName[MAX_PATH];
    char m_sDirectory[MAX_PATH];            // begins with the letter of the drive
    HANDLE m_hFind;
    IDirect3DTexture9* m_pImage;
    BOOL m_bHasImage;
    unsigned __int64 m_nLastWriteTime;
};

#endif
