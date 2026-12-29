///////////////////////////////////////////////////////////////////////////////
//  ccontentdownload.h
//
//  The content a player has downloaded: what is left of the console's
//  downloader.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CCONTENTDOWNLOAD_H_
#define _CCONTENTDOWNLOAD_H_

#include "exobase.h"

class CContentDownload
{
public:
    CContentDownload();

    BOOL PrepareDownloader();
    BOOL VerifyContent(const char* sDirectory);
    void DoDownloadedResourceDirectories(unsigned long nUser);
    BOOL IsLiveContentAvailable(CExoString sAlias);
};

#endif
