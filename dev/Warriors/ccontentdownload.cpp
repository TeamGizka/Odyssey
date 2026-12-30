///////////////////////////////////////////////////////////////////////////////
//  ccontentdownload.cpp
//
//  The content a player has downloaded. Only the question whether a package
//  is there is answered.
///////////////////////////////////////////////////////////////////////////////

#include "ccontentdownload.h"

CContentDownload::CContentDownload()
{
}

BOOL CContentDownload::PrepareDownloader()
{
    return FALSE;
}

BOOL CContentDownload::VerifyContent(const char* sDirectory)
{
    return FALSE;
}

void CContentDownload::DoDownloadedResourceDirectories(unsigned long nUser)
{
}

BOOL CContentDownload::IsLiveContentAvailable(CExoString sAlias)
{
    return g_pExoBase->m_pcExoAliasList->GetAliasPath(sAlias, 0).GetLength() != 0;
}
