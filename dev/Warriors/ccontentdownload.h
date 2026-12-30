//
//
//
//
//
//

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
